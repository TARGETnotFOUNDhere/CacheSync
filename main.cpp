/*
 * =============================================================================
 * FILE        : main.cpp
 * PROJECT     : CacheSync – Distributed Memory Directory Cluster Core
 * DESCRIPTION : Enterprise-style interactive console menu.
 *               Provides access to all 8 DSA modules plus analytics,
 *               simulation, search, and persistence.
 *
 * COMPILED WITH: g++ -std=c++17 -O2 -o CacheSync [all .cpp files]
 * =============================================================================
 */

#include "include/controller/CacheSyncController.h"
#include "include/common/utils.h"
#include <iostream>
#include <string>
#include <limits>

using namespace CacheSync;

// ─────────────────────────────────────────────────────────────────────────────
// Forward declarations
// ─────────────────────────────────────────────────────────────────────────────
void menuDistributionDirectory(CacheSyncController& ctrl);
void menuHistoryLog(CacheSyncController& ctrl);
void menuAccessPipeline(CacheSyncController& ctrl);
void menuMachineRegistry(CacheSyncController& ctrl);
void menuPageSorter(CacheSyncController& ctrl);
void menuClusterInfrastructure(CacheSyncController& ctrl);
void menuCoherenceChannel(CacheSyncController& ctrl);
void menuAlignmentController(CacheSyncController& ctrl);
void menuSearch(CacheSyncController& ctrl);
void printMainMenu();

int getIntInput(const std::string& prompt, int lo, int hi);
std::string getStringInput(const std::string& prompt);

// ─────────────────────────────────────────────────────────────────────────────
// MAIN
// ─────────────────────────────────────────────────────────────────────────────
int main() {
    CacheSyncController ctrl;

    printHeader("CACHESYNC – DISTRIBUTED MEMORY DIRECTORY CLUSTER CORE");
    std::cout << Color::BOLD_CYAN
              << "\n  DSA Using C++ – B.Tech CSE Project\n"
              << "  Version: " << VERSION << "\n"
              << Color::RESET;

    std::cout << Color::YELLOW
              << "\n  [1] Load sample data (recommended for first run)\n"
              << "  [2] Start with empty system\n"
              << "  [3] Load from saved files\n"
              << Color::RESET;
    int initChoice = getIntInput("  Choice", 1, 3);

    if (initChoice == 1) {
        ctrl.loadSampleData();
    } else if (initChoice == 3) {
        ctrl.loadAll("data");
    }

    bool running = true;
    while (running) {
        printMainMenu();
        int choice = getIntInput("  Enter choice", 0, 16);

        switch (choice) {
            // ── Module 1 – Distribution Directory ────────────────────────────
            case 1:  menuDistributionDirectory(ctrl); break;
            // ── Module 2 – History Log ────────────────────────────────────────
            case 2:  menuHistoryLog(ctrl);            break;
            // ── Module 3 – Access Pipeline ────────────────────────────────────
            case 3:  menuAccessPipeline(ctrl);        break;
            // ── Module 4 – Machine Registry ──────────────────────────────────
            case 4:  menuMachineRegistry(ctrl);       break;
            // ── Module 5 – Page Sorter ────────────────────────────────────────
            case 5:  menuPageSorter(ctrl);            break;
            // ── Module 6 – Cluster Infrastructure ───────────────────────────
            case 6:  menuClusterInfrastructure(ctrl); break;
            // ── Module 7 – Coherence Channel ─────────────────────────────────
            case 7:  menuCoherenceChannel(ctrl);      break;
            // ── Module 8 – Alignment Controller ─────────────────────────────
            case 8:  menuAlignmentController(ctrl);   break;
            // ── Analytics Dashboard ───────────────────────────────────────────
            case 9:
                ctrl.displayAnalytics();
                pressEnterToContinue();
                break;
            // ── Save Data ─────────────────────────────────────────────────────
            case 10:
                ctrl.saveAll("data");
                pressEnterToContinue();
                break;
            // ── Load Data ─────────────────────────────────────────────────────
            case 11:
                ctrl.loadAll("data");
                pressEnterToContinue();
                break;
            // ── Simulation Mode ───────────────────────────────────────────────
            case 12: {
                int steps = getIntInput("  Number of simulation steps (1-50)", 1, 50);
                ctrl.runSimulation(steps);
                pressEnterToContinue();
                break;
            }
            // ── Global Search ─────────────────────────────────────────────────
            case 13:
                menuSearch(ctrl);
                break;
            // ── Process Next Request ──────────────────────────────────────────
            case 14:
                ctrl.processNextRequest();
                pressEnterToContinue();
                break;
            // ── Process All Requests ─────────────────────────────────────────
            case 15:
                ctrl.processAllRequests();
                pressEnterToContinue();
                break;
            // ── Load Sample Data ──────────────────────────────────────────────
            case 16:
                ctrl.loadSampleData();
                pressEnterToContinue();
                break;
            // ── Exit ──────────────────────────────────────────────────────────
            case 0:
                printSubHeader("Goodbye!");
                std::cout << Color::BOLD_GREEN
                          << "  Thank you for using CacheSync.\n"
                          << Color::RESET;
                running = false;
                break;
        }
    }
    return 0;
}

// ─────────────────────────────────────────────────────────────────────────────
// MAIN MENU
// ─────────────────────────────────────────────────────────────────────────────
void printMainMenu() {
    std::cout << "\n";
    printSeparator('=', 60);
    std::cout << Color::BOLD_CYAN
              << "       CACHESYNC DISTRIBUTED MEMORY DIRECTORY SYSTEM\n"
              << Color::RESET;
    printSeparator('=', 60);
    std::cout
        << Color::BOLD_YELLOW << "  DSA MODULES:\n" << Color::RESET
        << "  [1]  Distribution Directory     " << Color::CYAN << "[Hash Table]\n"  << Color::RESET
        << "  [2]  History Log                " << Color::CYAN << "[Doubly Linked List]\n" << Color::RESET
        << "  [3]  Access Pipeline            " << Color::CYAN << "[Queue]\n" << Color::RESET
        << "  [4]  Machine Registry           " << Color::CYAN << "[Hash Table]\n" << Color::RESET
        << "  [5]  Page Sorter                " << Color::CYAN << "[Heap Sort]\n" << Color::RESET
        << "  [6]  Cluster Infrastructure     " << Color::CYAN << "[Graph – Adj List]\n" << Color::RESET
        << "  [7]  Coherence Channel          " << Color::CYAN << "[Dijkstra Algorithm]\n" << Color::RESET
        << "  [8]  Alignment Controller       " << Color::CYAN << "[Binary Search Tree]\n" << Color::RESET
        << Color::BOLD_YELLOW << "  SYSTEM:\n" << Color::RESET
        << "  [9]  Analytics Dashboard\n"
        << "  [10] Save All Data\n"
        << "  [11] Load Saved Data\n"
        << "  [12] Simulation Mode\n"
        << "  [13] Global Search\n"
        << "  [14] Process Next Request\n"
        << "  [15] Process All Requests\n"
        << "  [16] Reload Sample Data\n"
        << Color::RED << "  [0]  Exit\n" << Color::RESET;
    printSeparator('=', 60);
}

// ─────────────────────────────────────────────────────────────────────────────
// MODULE 1 – Distribution Directory
// ─────────────────────────────────────────────────────────────────────────────
void menuDistributionDirectory(CacheSyncController& ctrl) {
    auto& dir = ctrl.getDirectory();
    while (true) {
        printSubHeader("Distribution Directory [Hash Table]");
        std::cout << "  [1] Display all blocks\n"
                  << "  [2] Add block\n"
                  << "  [3] Remove block\n"
                  << "  [4] Search block\n"
                  << "  [5] Update block state\n"
                  << "  [6] Add sharer\n"
                  << "  [7] Invalidate block\n"
                  << "  [8] Directory stats\n"
                  << "  [0] Back\n";
        int c = getIntInput("  Choice", 0, 8);
        if (c == 0) break;
        if (c == 1) { dir.display(); pressEnterToContinue(); }
        else if (c == 2) {
            int id      = getIntInput("Block ID", 1, 9999);
            std::string owner = getStringInput("Owner serial ID");
            dir.addBlock(id, owner);
            pressEnterToContinue();
        } else if (c == 3) {
            int id = getIntInput("Block ID to remove", 1, 9999);
            dir.removeBlock(id);
            pressEnterToContinue();
        } else if (c == 4) {
            int id = getIntInput("Block ID to search", 1, 9999);
            dir.displayBlock(id);
            pressEnterToContinue();
        } else if (c == 5) {
            int id = getIntInput("Block ID", 1, 9999);
            std::cout << "  State: [0]INVALID [1]SHARED [2]EXCLUSIVE [3]MODIFIED\n";
            int s = getIntInput("  State", 0, 3);
            dir.updateBlockState(id, static_cast<PageState>(s));
            pressEnterToContinue();
        } else if (c == 6) {
            int id = getIntInput("Block ID", 1, 9999);
            std::string m = getStringInput("Machine serial to add as sharer");
            dir.addSharer(id, m);
            pressEnterToContinue();
        } else if (c == 7) {
            int id = getIntInput("Block ID to invalidate", 1, 9999);
            dir.invalidateBlock(id);
            pressEnterToContinue();
        } else if (c == 8) {
            dir.displayStats();
            pressEnterToContinue();
        }
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// MODULE 2 – History Log
// ─────────────────────────────────────────────────────────────────────────────
void menuHistoryLog(CacheSyncController& ctrl) {
    auto& log = ctrl.getLog();
    while (true) {
        printSubHeader("History Log [Doubly Linked List]");
        std::cout << "  [1] Display all (forward traversal)\n"
                  << "  [2] Display backward (rollback view)\n"
                  << "  [3] Print last N entries\n"
                  << "  [4] Search by block ID\n"
                  << "  [5] Search by machine\n"
                  << "  [6] Search by operation type\n"
                  << "  [7] Add log entry manually\n"
                  << "  [8] Remove last entry\n"
                  << "  [9] Log statistics\n"
                  << "  [0] Back\n";
        int c = getIntInput("  Choice", 0, 9);
        if (c == 0) break;
        if (c == 1) { log.traverseForward();  pressEnterToContinue(); }
        else if (c == 2) { log.traverseBackward(); pressEnterToContinue(); }
        else if (c == 3) {
            int n = getIntInput("How many recent entries", 1, 100);
            log.printRecent(n); pressEnterToContinue();
        } else if (c == 4) {
            int id = getIntInput("Block ID", 0, 9999);
            log.searchByBlock(id); pressEnterToContinue();
        } else if (c == 5) {
            std::string m = getStringInput("Machine serial ID");
            log.searchByMachine(m); pressEnterToContinue();
        } else if (c == 6) {
            std::cout << "  [0]READ [1]WRITE [2]INVALIDATE [3]EVICT [4]FETCH\n";
            int op = getIntInput("  Op type", 0, 4);
            log.searchByOperation(static_cast<OpType>(op)); pressEnterToContinue();
        } else if (c == 7) {
            std::string m = getStringInput("Machine ID");
            int blk = getIntInput("Block ID", 0, 9999);
            std::cout << "  [0]READ [1]WRITE [2]INVALIDATE [3]EVICT\n";
            int op = getIntInput("  Op type", 0, 3);
            std::string oldS = getStringInput("Old state");
            std::string newS = getStringInput("New state");
            log.appendLog(static_cast<OpType>(op), m, blk, oldS, newS);
            pressEnterToContinue();
        } else if (c == 8) {
            log.removeLast();
            pressEnterToContinue();
        } else if (c == 9) {
            log.displayStats(); pressEnterToContinue();
        }
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// MODULE 3 – Access Pipeline
// ─────────────────────────────────────────────────────────────────────────────
void menuAccessPipeline(CacheSyncController& ctrl) {
    auto& p = ctrl.getPipeline();
    while (true) {
        printSubHeader("Access Pipeline [Queue – FIFO]");
        std::cout << "  [1] Display pending requests\n"
                  << "  [2] Enqueue a new request\n"
                  << "  [3] Process next request (dequeue)\n"
                  << "  [4] Peek at front request\n"
                  << "  [5] Process all requests\n"
                  << "  [6] Pipeline statistics\n"
                  << "  [0] Back\n";
        int c = getIntInput("  Choice", 0, 6);
        if (c == 0) break;
        if (c == 1) { p.display(); pressEnterToContinue(); }
        else if (c == 2) {
            std::string m = getStringInput("Machine serial ID");
            int blk = getIntInput("Block ID", 0, 9999);
            std::cout << "  [0]READ [1]WRITE [2]INVALIDATE [3]EVICT\n";
            int t = getIntInput("  Request type", 0, 3);
            p.enqueue(static_cast<ReqType>(t), m, blk);
            pressEnterToContinue();
        } else if (c == 3) {
            ctrl.processNextRequest();
            pressEnterToContinue();
        } else if (c == 4) {
            if (!p.isEmpty()) {
                const auto& r = p.peek();
                std::cout << "  Front: #" << r.reqId
                          << " [" << reqTypeToString(r.type) << "]"
                          << " Machine: " << r.machineId
                          << " Block: " << r.blockId << "\n";
            } else printInfo("Pipeline is empty.");
            pressEnterToContinue();
        } else if (c == 5) {
            ctrl.processAllRequests();
            pressEnterToContinue();
        } else if (c == 6) {
            p.displayStats(); pressEnterToContinue();
        }
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// MODULE 4 – Machine Registry
// ─────────────────────────────────────────────────────────────────────────────
void menuMachineRegistry(CacheSyncController& ctrl) {
    auto& reg = ctrl.getRegistry();
    while (true) {
        printSubHeader("Machine Registry [Hash Table]");
        std::cout << "  [1] Display all machines\n"
                  << "  [2] Register a machine\n"
                  << "  [3] Search machine\n"
                  << "  [4] Update machine status\n"
                  << "  [5] Deregister a machine\n"
                  << "  [0] Back\n";
        int c = getIntInput("  Choice", 0, 5);
        if (c == 0) break;
        if (c == 1) { reg.display(); pressEnterToContinue(); }
        else if (c == 2) {
            std::string id   = getStringInput("Serial ID (e.g. SN-X9999)");
            std::string host = getStringInput("Hostname");
            std::string ip   = getStringInput("IP Address");
            int cores = getIntInput("CPU cores", 1, 128);
            int mem   = getIntInput("Memory GB", 1, 512);
            reg.registerMachine(id, host, ip, cores, mem);
            // Also add to graph
            ctrl.getGraph().addNode(id);
            pressEnterToContinue();
        } else if (c == 3) {
            std::string id = getStringInput("Serial ID");
            reg.displayMachine(id); pressEnterToContinue();
        } else if (c == 4) {
            std::string id = getStringInput("Serial ID");
            std::cout << "  [0]ONLINE [1]OFFLINE [2]BUSY [3]MAINTENANCE\n";
            int s = getIntInput("  Status", 0, 3);
            reg.updateStatus(id, static_cast<MachineStatus>(s));
            pressEnterToContinue();
        } else if (c == 5) {
            std::string id = getStringInput("Serial ID");
            reg.deregisterMachine(id); pressEnterToContinue();
        }
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// MODULE 5 – Page Sorter
// ─────────────────────────────────────────────────────────────────────────────
void menuPageSorter(CacheSyncController& ctrl) {
    auto& sorter = ctrl.getSorter();
    while (true) {
        printSubHeader("Page Sorter [Heap Sort]");
        std::cout << "  [1] Load pages from directory\n"
                  << "  [2] Run Heap Sort (ascending by frequency)\n"
                  << "  [3] Run Heap Sort with step-by-step trace\n"
                  << "  [4] Display sorted ranking\n"
                  << "  [5] Get top K eviction candidates\n"
                  << "  [6] Get top K hot pages\n"
                  << "  [7] Add page manually\n"
                  << "  [8] Display current pages\n"
                  << "  [0] Back\n";
        int c = getIntInput("  Choice", 0, 8);
        if (c == 0) break;
        if (c == 1) {
            sorter.loadFromDirectory(ctrl.getDirectory());
            pressEnterToContinue();
        } else if (c == 2) {
            sorter.setVerbose(false);
            sorter.heapSort();
            sorter.displayRanking();
            pressEnterToContinue();
        } else if (c == 3) {
            sorter.setVerbose(true);
            sorter.loadFromDirectory(ctrl.getDirectory());
            sorter.heapSort();
            sorter.setVerbose(false);
            pressEnterToContinue();
        } else if (c == 4) {
            sorter.displayRanking(); pressEnterToContinue();
        } else if (c == 5) {
            int k = getIntInput("How many eviction candidates", 1, 20);
            auto cands = sorter.getTopKEvictionCandidates(k);
            printSubHeader("Top " + std::to_string(k) + " Eviction Candidates");
            for (int i = 0; i < static_cast<int>(cands.size()); ++i) {
                std::cout << "  " << (i+1) << ". Block " << cands[i].blockId
                          << " | freq=" << cands[i].accessFreq
                          << " | owner=" << cands[i].ownerId << "\n";
            }
            pressEnterToContinue();
        } else if (c == 6) {
            int k = getIntInput("How many hot pages", 1, 20);
            auto hot = sorter.getTopKHotPages(k);
            printSubHeader("Top " + std::to_string(k) + " Hot Pages");
            for (int i = 0; i < static_cast<int>(hot.size()); ++i) {
                std::cout << "  " << (i+1) << ". Block " << hot[i].blockId
                          << " | freq=" << hot[i].accessFreq
                          << " | owner=" << hot[i].ownerId << "\n";
            }
            pressEnterToContinue();
        } else if (c == 7) {
            int id   = getIntInput("Block ID", 1, 9999);
            int freq = getIntInput("Access frequency", 0, 9999);
            std::string owner = getStringInput("Owner serial ID");
            sorter.addPage(id, freq, owner, PageState::SHARED, 1);
            pressEnterToContinue();
        } else if (c == 8) {
            sorter.display(); pressEnterToContinue();
        }
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// MODULE 6 – Cluster Infrastructure
// ─────────────────────────────────────────────────────────────────────────────
void menuClusterInfrastructure(CacheSyncController& ctrl) {
    auto& g = ctrl.getGraph();
    while (true) {
        printSubHeader("Cluster Infrastructure [Graph – Adjacency List]");
        std::cout << "  [1] Display adjacency list\n"
                  << "  [2] Display adjacency matrix\n"
                  << "  [3] Add node\n"
                  << "  [4] Add edge\n"
                  << "  [5] Remove edge\n"
                  << "  [0] Back\n";
        int c = getIntInput("  Choice", 0, 5);
        if (c == 0) break;
        if (c == 1) { g.display(); pressEnterToContinue(); }
        else if (c == 2) { g.displayAdjMatrix(); pressEnterToContinue(); }
        else if (c == 3) {
            std::string label = getStringInput("Node label (machine serial)");
            g.addNode(label); pressEnterToContinue();
        } else if (c == 4) {
            int src = getIntInput("Source node index", 0, g.getNodeCount()-1);
            int dst = getIntInput("Dest node index",   0, g.getNodeCount()-1);
            int lat = getIntInput("Latency (ms)",      1, 9999);
            int bw  = getIntInput("Bandwidth (Mbps)",  1, 100000);
            g.addEdge(src, dst, lat, bw); pressEnterToContinue();
        } else if (c == 5) {
            int src = getIntInput("Source node index", 0, g.getNodeCount()-1);
            int dst = getIntInput("Dest node index",   0, g.getNodeCount()-1);
            g.removeEdge(src, dst); pressEnterToContinue();
        }
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// MODULE 7 – Coherence Channel
// ─────────────────────────────────────────────────────────────────────────────
void menuCoherenceChannel(CacheSyncController& ctrl) {
    auto* ch = ctrl.getChannel();
    auto& g  = ctrl.getGraph();
    while (true) {
        printSubHeader("Coherence Channel [Dijkstra's Algorithm]");
        std::cout << "  [1] Find shortest path (by node index)\n"
                  << "  [2] Find shortest path (by machine serial ID)\n"
                  << "  [3] Show all shortest paths from a source\n"
                  << "  [4] Send coherence message\n"
                  << "  [0] Back\n";
        int c = getIntInput("  Choice", 0, 4);
        if (c == 0) break;
        if (c == 1) {
            int src = getIntInput("Source node index", 0, g.getNodeCount()-1);
            int dst = getIntInput("Dest node index",   0, g.getNodeCount()-1);
            auto r = ch->findShortestPath(src, dst);
            ch->displayPath(r); pressEnterToContinue();
        } else if (c == 2) {
            std::string src = getStringInput("Source machine serial");
            std::string dst = getStringInput("Dest machine serial");
            auto r = ch->findShortestPathByLabel(src, dst);
            ch->displayPath(r); pressEnterToContinue();
        } else if (c == 3) {
            int src = getIntInput("Source node index", 0, g.getNodeCount()-1);
            ch->displayAllPaths(src); pressEnterToContinue();
        } else if (c == 4) {
            int src = getIntInput("Source node index", 0, g.getNodeCount()-1);
            int dst = getIntInput("Dest node index",   0, g.getNodeCount()-1);
            int blk = getIntInput("Block ID", 0, 9999);
            std::string msgType = getStringInput("Message type (e.g. INVALIDATE)");
            ch->sendCoherenceMessage(src, dst, msgType, blk);
            pressEnterToContinue();
        }
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// MODULE 8 – Alignment Controller
// ─────────────────────────────────────────────────────────────────────────────
void menuAlignmentController(CacheSyncController& ctrl) {
    auto& ac = ctrl.getAlignment();
    while (true) {
        printSubHeader("Alignment Controller [Binary Search Tree]");
        std::cout << "  [1] Display all partitions (inorder BST)\n"
                  << "  [2] Insert partition\n"
                  << "  [3] Search partition by start address\n"
                  << "  [4] Delete partition\n"
                  << "  [5] Inorder traversal (sorted)\n"
                  << "  [6] Check address alignment\n"
                  << "  [7] Find nearest aligned address\n"
                  << "  [8] Range query [lo, hi]\n"
                  << "  [9] Statistics\n"
                  << "  [0] Back\n";
        int c = getIntInput("  Choice", 0, 9);
        if (c == 0) break;
        if (c == 1) { ac.display(); pressEnterToContinue(); }
        else if (c == 2) {
            int start = getIntInput("Start address (decimal)", 0, 999999999);
            int end   = getIntInput("End address   (decimal)", start+1, 999999999);
            int align = getIntInput("Alignment (e.g. 4096)", 1, 65536);
            std::cout << "  [0]PRIMARY [1]SECONDARY [2]CACHE_REGION [3]SWAP\n";
            int t     = getIntInput("  Type", 0, 3);
            std::string m = getStringInput("Machine serial ID");
            std::string l = getStringInput("Partition label");
            ac.insertPartition(start, end, align,
                               static_cast<PartitionType>(t), m, l);
            pressEnterToContinue();
        } else if (c == 3) {
            int addr = getIntInput("Start address", 0, 999999999);
            auto* p = ac.searchPartition(addr);
            if (p) std::cout << "  Found: " << p->label << " [" << p->size << " bytes]\n";
            pressEnterToContinue();
        } else if (c == 4) {
            int addr = getIntInput("Start address to delete", 0, 999999999);
            ac.deletePartition(addr); pressEnterToContinue();
        } else if (c == 5) {
            ac.inorderTraversal(); pressEnterToContinue();
        } else if (c == 6) {
            int addr  = getIntInput("Address to check", 0, 999999999);
            int align = getIntInput("Alignment requirement", 1, 65536);
            ac.isAddressAligned(addr, align); pressEnterToContinue();
        } else if (c == 7) {
            int addr  = getIntInput("Base address", 0, 999999999);
            int align = getIntInput("Alignment", 1, 65536);
            ac.findNearestAligned(addr, align); pressEnterToContinue();
        } else if (c == 8) {
            int lo = getIntInput("Range low  (decimal)", 0, 999999999);
            int hi = getIntInput("Range high (decimal)", lo, 999999999);
            auto results = ac.rangeQuery(lo, hi);
            printSubHeader("Range Query Results");
            if (results.empty()) printInfo("No partitions in range.");
            for (const auto& r : results)
                std::cout << "  0x" << std::hex << r.startAddress << std::dec
                          << " → " << r.label << " (" << r.size << "B)\n";
            pressEnterToContinue();
        } else if (c == 9) {
            ac.displayStats(); pressEnterToContinue();
        }
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// GLOBAL SEARCH
// ─────────────────────────────────────────────────────────────────────────────
void menuSearch(CacheSyncController& ctrl) {
    printSubHeader("Global Search");
    std::cout << "  Enter a Block ID, Machine Serial ID, or any keyword:\n";
    std::string q = getStringInput("  Search query");
    ctrl.globalSearch(q);
    pressEnterToContinue();
}

// ─────────────────────────────────────────────────────────────────────────────
// Input Helpers
// ─────────────────────────────────────────────────────────────────────────────
int getIntInput(const std::string& prompt, int lo, int hi) {
    int val;
    while (true) {
        std::cout << Color::YELLOW << "  " << prompt
                  << " [" << lo << "-" << hi << "]: " << Color::RESET;
        if (std::cin >> val && val >= lo && val <= hi) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return val;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        printError("Invalid input. Enter a number between " +
                   std::to_string(lo) + " and " + std::to_string(hi));
    }
}

std::string getStringInput(const std::string& prompt) {
    std::string val;
    std::cout << Color::YELLOW << "  " << prompt << ": " << Color::RESET;
    std::getline(std::cin, val);
    while (val.empty()) {
        printError("Input cannot be empty.");
        std::cout << Color::YELLOW << "  " << prompt << ": " << Color::RESET;
        std::getline(std::cin, val);
    }
    return val;
}
