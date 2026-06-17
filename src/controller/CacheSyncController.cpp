/*
 * =============================================================================
 * FILE        : CacheSyncController.cpp
 * MODULE      : Central Orchestrator
 * =============================================================================
 */

#include "../../include/controller/CacheSyncController.h"
#include <cstdlib>
#include <ctime>

namespace CacheSync {

    CacheSyncController::CacheSyncController()
        : pipeline_(MAX_QUEUE_SIZE), sorter_(false), graph_(false) {
        channel_  = new CoherenceChannel(graph_);
        analytics_ = new Analytics(directory_, registry_, log_,
                                    pipeline_, graph_, alignment_);
        std::srand(static_cast<unsigned>(std::time(nullptr)));
    }

    CacheSyncController::~CacheSyncController() {
        delete channel_;
        delete analytics_;
    }

// ─────────────────────────────────────────────────────────────────────────────
// loadSampleData – Pre-populate system with demo data
// ─────────────────────────────────────────────────────────────────────────────
    void CacheSyncController::loadSampleData() {
        printHeader("LOADING SAMPLE DATA");

        // ── Register Machines ─────────────────────────────────────────────────
        printSubHeader("Registering Cluster Machines");
        registry_.registerMachine("SN-A1001", "node-alpha",   "192.168.1.10", 8, 16);
        registry_.registerMachine("SN-B2002", "node-beta",    "192.168.1.11", 4, 8);
        registry_.registerMachine("SN-C3003", "node-gamma",   "192.168.1.12", 16, 32);
        registry_.registerMachine("SN-D4004", "node-delta",   "192.168.1.13", 8, 16);
        registry_.registerMachine("SN-E5005", "node-epsilon", "192.168.1.14", 4, 8);

        // ── Build Cluster Graph ───────────────────────────────────────────────
        printSubHeader("Building Cluster Topology");
        int a = graph_.addNode("SN-A1001");
        int b = graph_.addNode("SN-B2002");
        int c = graph_.addNode("SN-C3003");
        int d = graph_.addNode("SN-D4004");
        int e = graph_.addNode("SN-E5005");

        graph_.addEdge(a, b, 10, 1000);
        graph_.addEdge(b, c, 20, 500);
        graph_.addEdge(a, c, 50, 200);
        graph_.addEdge(c, d, 15, 800);
        graph_.addEdge(d, e, 25, 600);
        graph_.addEdge(b, d, 35, 400);
        graph_.addEdge(a, e, 70, 100);

        // Rebuild channel after graph is populated
        delete channel_;
        channel_ = new CoherenceChannel(graph_);

        // ── Add Cache Blocks ──────────────────────────────────────────────────
        printSubHeader("Populating Distribution Directory");
        directory_.addBlock(101, "SN-A1001");
        directory_.addBlock(102, "SN-B2002");
        directory_.addBlock(103, "SN-C3003");
        directory_.addBlock(104, "SN-A1001");
        directory_.addBlock(105, "SN-D4004");
        directory_.addBlock(106, "SN-E5005");
        directory_.addBlock(107, "SN-B2002");
        directory_.addBlock(108, "SN-C3003");

        // Set some as shared
        directory_.addSharer(101, "SN-B2002");
        directory_.addSharer(101, "SN-C3003");
        directory_.addSharer(103, "SN-D4004");

        // Simulate accesses
        for (int i = 0; i < 15; ++i) directory_.incrementAccess(101);
        for (int i = 0; i < 8;  ++i) directory_.incrementAccess(102);
        for (int i = 0; i < 22; ++i) directory_.incrementAccess(103);
        for (int i = 0; i < 3;  ++i) directory_.incrementAccess(104);
        for (int i = 0; i < 11; ++i) directory_.incrementAccess(105);
        for (int i = 0; i < 6;  ++i) directory_.incrementAccess(106);

        // ── Enqueue Requests ──────────────────────────────────────────────────
        printSubHeader("Loading Request Pipeline");
        pipeline_.enqueue(ReqType::READ_REQ,  "SN-A1001", 101);
        pipeline_.enqueue(ReqType::WRITE_REQ, "SN-B2002", 102);
        pipeline_.enqueue(ReqType::READ_REQ,  "SN-C3003", 103);
        pipeline_.enqueue(ReqType::WRITE_REQ, "SN-A1001", 104);
        pipeline_.enqueue(ReqType::EVICT_REQ, "SN-D4004", 106);

        // ── History Log ───────────────────────────────────────────────────────
        printSubHeader("Seeding History Log");
        log_.appendLog(OpType::REGISTER, "SN-A1001", -1, "", "REGISTERED");
        log_.appendLog(OpType::READ,     "SN-A1001", 101, "INVALID",   "SHARED");
        log_.appendLog(OpType::WRITE,    "SN-B2002", 102, "SHARED",    "MODIFIED");
        log_.appendLog(OpType::INVALIDATE,"SN-B2002", 102, "MODIFIED",  "INVALID");
        log_.appendLog(OpType::FETCH,    "SN-C3003", 103, "INVALID",   "EXCLUSIVE");
        log_.appendLog(OpType::WRITE,    "SN-A1001", 104, "EXCLUSIVE", "MODIFIED");
        log_.appendLog(OpType::EVICT,    "SN-E5005", 106, "SHARED",    "INVALID");

        // ── Storage Partitions ────────────────────────────────────────────────
        printSubHeader("Defining Storage Partitions");
        alignment_.insertPartition(0x00000000, 0x000FFFFF, 4096,
                                    PartitionType::PRIMARY,      "SN-A1001", "OS-Kernel");
        alignment_.insertPartition(0x00100000, 0x001FFFFF, 4096,
                                    PartitionType::CACHE_REGION, "SN-A1001", "L3-Cache");
        alignment_.insertPartition(0x00200000, 0x003FFFFF, 4096,
                                    PartitionType::SECONDARY,    "SN-B2002", "App-Heap");
        alignment_.insertPartition(0x00400000, 0x005FFFFF, 4096,
                                    PartitionType::SWAP_SPACE,   "SN-C3003", "Swap");
        alignment_.insertPartition(0x00600000, 0x007FFFFF, 4096,
                                    PartitionType::CACHE_REGION, "SN-D4004", "Coherence-Buf");

        printSuccess("Sample data loaded successfully!");
    }

// ─────────────────────────────────────────────────────────────────────────────
// Protocol Handlers
// ─────────────────────────────────────────────────────────────────────────────
    void CacheSyncController::handleReadProtocol(const AccessRequest& req) {
        printSubHeader("READ Protocol – Block " + std::to_string(req.blockId));
        CacheBlock* blk = directory_.lookupBlock(req.blockId);
        if (!blk) {
            printError("Block not found in directory.");
            log_.appendLog(OpType::READ, req.machineId, req.blockId, "MISS", "NOT_FOUND");
            return;
        }
        std::string oldState = pageStateToString(blk->state);
        if (blk->state == PageState::MODIFIED) {
            // Downgrade owner's copy to SHARED
            int ownerIdx = graph_.getNodeIndex(blk->ownerId);
            int reqIdx   = graph_.getNodeIndex(req.machineId);
            if (ownerIdx >= 0 && reqIdx >= 0)
                channel_->sendCoherenceMessage(reqIdx, ownerIdx, "FETCH-SHARED",
                                                req.blockId);
            directory_.updateBlockState(req.blockId, PageState::SHARED);
        }
        directory_.addSharer(req.blockId, req.machineId);
        directory_.incrementAccess(req.blockId);
        log_.appendLog(OpType::READ, req.machineId, req.blockId,
                       oldState, pageStateToString(blk->state));
        registry_.incrementRequestCount(req.machineId);
        registry_.incrementCachedBlocks(req.machineId);
        printSuccess("READ complete. Block " + std::to_string(req.blockId) +
                     " → SHARED with " + req.machineId);
    }

    void CacheSyncController::handleWriteProtocol(const AccessRequest& req) {
        printSubHeader("WRITE Protocol – Block " + std::to_string(req.blockId));
        CacheBlock* blk = directory_.lookupBlock(req.blockId);
        if (!blk) {
            printError("Block not found.");
            return;
        }
        std::string oldState = pageStateToString(blk->state);

        // Invalidate all sharers (coherence broadcast)
        if (!blk->sharers.empty()) {
            std::vector<int> sharerIndices;
            for (const auto& s : blk->sharers) {
                int idx = graph_.getNodeIndex(s);
                if (idx >= 0) sharerIndices.push_back(idx);
            }
            int srcIdx = graph_.getNodeIndex(req.machineId);
            if (srcIdx >= 0)
                channel_->broadcastInvalidate(srcIdx, sharerIndices, req.blockId);
        }

        directory_.invalidateBlock(req.blockId);
        directory_.updateBlockState(req.blockId, PageState::MODIFIED, req.machineId);
        directory_.incrementAccess(req.blockId);
        log_.appendLog(OpType::WRITE, req.machineId, req.blockId,
                       oldState, "MODIFIED",
                       "Sharers invalidated: " + std::to_string(blk->sharers.size()));
        registry_.incrementRequestCount(req.machineId);
        printSuccess("WRITE complete. Block " + std::to_string(req.blockId) +
                     " → MODIFIED | Owner: " + req.machineId);
    }

    void CacheSyncController::handleInvalidateProtocol(const AccessRequest& req) {
        printSubHeader("INVALIDATE Protocol – Block " + std::to_string(req.blockId));
        CacheBlock* blk = directory_.lookupBlock(req.blockId);
        if (!blk) return;
        std::string oldState = pageStateToString(blk->state);
        directory_.invalidateBlock(req.blockId);
        log_.appendLog(OpType::INVALIDATE, req.machineId, req.blockId,
                       oldState, "INVALID");
        printSuccess("Block " + std::to_string(req.blockId) + " invalidated.");
    }

    void CacheSyncController::handleEvictProtocol(const AccessRequest& req) {
        printSubHeader("EVICT Protocol – Block " + std::to_string(req.blockId));
        CacheBlock* blk = directory_.lookupBlock(req.blockId);
        if (!blk) return;
        std::string oldState = pageStateToString(blk->state);
        directory_.removeBlock(req.blockId);
        log_.appendLog(OpType::EVICT, req.machineId, req.blockId,
                       oldState, "EVICTED");
        registry_.incrementCachedBlocks(req.machineId, -1);
        printSuccess("Block " + std::to_string(req.blockId) + " evicted.");
    }

// ─────────────────────────────────────────────────────────────────────────────
// processNextRequest – Dequeue and execute one request
// ─────────────────────────────────────────────────────────────────────────────
    bool CacheSyncController::processNextRequest() {
        if (pipeline_.isEmpty()) {
            printInfo("No pending requests in pipeline.");
            return false;
        }
        AccessRequest req = pipeline_.dequeue();
        switch (req.type) {
            case ReqType::READ_REQ:        handleReadProtocol(req);       break;
            case ReqType::WRITE_REQ:       handleWriteProtocol(req);      break;
            case ReqType::INVALIDATE_REQ:  handleInvalidateProtocol(req); break;
            case ReqType::EVICT_REQ:       handleEvictProtocol(req);      break;
        }
        return true;
    }

    void CacheSyncController::processAllRequests() {
        printHeader("PROCESSING ALL PIPELINE REQUESTS");
        int count = 0;
        while (!pipeline_.isEmpty()) {
            processNextRequest();
            ++count;
        }
        printSuccess("All " + std::to_string(count) + " requests processed.");
    }

// ─────────────────────────────────────────────────────────────────────────────
// runSimulation – Generate and process random events
// ─────────────────────────────────────────────────────────────────────────────
    void CacheSyncController::runSimulation(int steps) {
        printHeader("SIMULATION MODE – " + std::to_string(steps) + " Steps");

        std::vector<std::string> machines = registry_.getAllSerialIds();
        if (machines.empty()) {
            printError("No machines registered. Load sample data first.");
            return;
        }
        auto allBlocks = directory_.getAllBlocks();
        if (allBlocks.empty()) {
            printError("No blocks in directory. Load sample data first.");
            return;
        }

        for (int step = 1; step <= steps; ++step) {
            std::cout << Color::BOLD_YELLOW
                      << "\n  ── Simulation Step " << step << "/" << steps
                      << " ──────────────────\n"
                      << Color::RESET;

            std::string machine = machines[std::rand() % machines.size()];
            auto& blk = allBlocks[std::rand() % allBlocks.size()];
            int blockId = blk.blockId;

            int action = std::rand() % 4;
            switch (action) {
                case 0:
                    printInfo("[SIM] Enqueue READ  | Machine: " + machine +
                              " | Block: " + std::to_string(blockId));
                    pipeline_.enqueue(ReqType::READ_REQ, machine, blockId);
                    break;
                case 1:
                    printInfo("[SIM] Enqueue WRITE | Machine: " + machine +
                              " | Block: " + std::to_string(blockId));
                    pipeline_.enqueue(ReqType::WRITE_REQ, machine, blockId);
                    break;
                case 2:
                    printInfo("[SIM] Random access frequency bump on Block " +
                              std::to_string(blockId));
                    directory_.incrementAccess(blockId);
                    log_.appendLog(OpType::UPDATE, machine, blockId,
                                   "ACTIVE", "ACTIVE", "[SIM]");
                    break;
                case 3:
                    if (!pipeline_.isEmpty()) {
                        printInfo("[SIM] Process next request from pipeline");
                        processNextRequest();
                    }
                    break;
            }
        }

        printSuccess("Simulation complete. Processing remaining pipeline...");
        processAllRequests();
    }

// ─────────────────────────────────────────────────────────────────────────────
// globalSearch
// ─────────────────────────────────────────────────────────────────────────────
    void CacheSyncController::globalSearch(const std::string& query) const {
        printHeader("GLOBAL SEARCH: \"" + query + "\"");

        // Try as integer (block ID or partition address)
        bool isNum = !query.empty() &&
                     std::all_of(query.begin(), query.end(), ::isdigit);

        if (isNum) {
            int id = std::stoi(query);
            std::cout << Color::BOLD_CYAN << "\n  [Directory]\n" << Color::RESET;
            if (directory_.exists(id)) {
                const_cast<DistributionDirectory&>(directory_).lookupBlock(id);
                const_cast<DistributionDirectory&>(directory_).displayBlock(id);
            } else printInfo("Block " + query + " not in directory.");

            std::cout << Color::BOLD_CYAN << "\n  [History Log – Block]\n" << Color::RESET;
            log_.searchByBlock(id);
        }

        // Try as machine serial
        std::cout << Color::BOLD_CYAN << "\n  [Machine Registry]\n" << Color::RESET;
        if (registry_.exists(query)) {
            registry_.displayMachine(query);
        } else printInfo("Machine \"" + query + "\" not found.");

        std::cout << Color::BOLD_CYAN << "\n  [History Log – Machine]\n" << Color::RESET;
        log_.searchByMachine(query);
    }

// ─────────────────────────────────────────────────────────────────────────────
// Persistence
// ─────────────────────────────────────────────────────────────────────────────
    void CacheSyncController::saveAll(const std::string& dataDir) const {
        printSubHeader("Saving All Data");
        directory_.saveToFile(dataDir + "/directory.txt");
        registry_.saveToFile(dataDir + "/machines.txt");
        log_.saveToFile(dataDir + "/logs.txt");
        pipeline_.saveToFile(dataDir + "/requests.txt");
        sorter_.saveToFile(dataDir + "/pages.txt");
        graph_.saveToFile(dataDir + "/graph.txt");
        alignment_.saveToFile(dataDir + "/partitions.txt");
        printSuccess("All data saved to " + dataDir);
    }

    void CacheSyncController::loadAll(const std::string& dataDir) {
        printSubHeader("Loading All Data");
        directory_.loadFromFile(dataDir + "/directory.txt");
        registry_.loadFromFile(dataDir + "/machines.txt");
        log_.loadFromFile(dataDir + "/logs.txt");
        pipeline_.loadFromFile(dataDir + "/requests.txt");
        sorter_.loadFromFile(dataDir + "/pages.txt");
        graph_.loadFromFile(dataDir + "/graph.txt");
        alignment_.loadFromFile(dataDir + "/partitions.txt");
        delete channel_;
        channel_ = new CoherenceChannel(graph_);
    }

    void CacheSyncController::displayAnalytics() {
        analytics_->displayDashboard();
    }

} // namespace CacheSync
