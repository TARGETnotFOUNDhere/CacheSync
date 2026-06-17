/*
 * =============================================================================
 * FILE        : AccessPipeline.cpp
 * MODULE      : Access Pipeline
 * DSA         : Queue (std::queue – FIFO)
 * =============================================================================
 */

#include "../../include/pipeline/AccessPipeline.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <stdexcept>

namespace CacheSync {

    AccessPipeline::AccessPipeline(int maxCapacity)
        : nextReqId_(1), totalProcessed_(0), maxCapacity_(maxCapacity) {}

// ─────────────────────────────────────────────────────────────────────────────
// enqueue – PUSH to BACK → O(1)
// ─────────────────────────────────────────────────────────────────────────────
    bool AccessPipeline::enqueue(ReqType type, const std::string& machineId,
                                  int blockId, int priority) {
        if (static_cast<int>(pipeline_.size()) >= maxCapacity_) {
            printError("Pipeline is full. Max capacity: " +
                       std::to_string(maxCapacity_));
            return false;
        }
        if (!isValidId(machineId)) {
            printError("Invalid machine ID.");
            return false;
        }
        if (blockId < 0) {
            printError("Invalid block ID.");
            return false;
        }

        AccessRequest req(nextReqId_++, type, machineId, blockId, priority);
        pipeline_.push(req);   // O(1) push

        printSuccess("Request #" + std::to_string(req.reqId) +
                     " enqueued [" + reqTypeToString(type) +
                     "] | Machine: " + machineId +
                     " | Block: " + std::to_string(blockId) +
                     " | Queue size: " + std::to_string(pipeline_.size()));
        return true;
    }

// ─────────────────────────────────────────────────────────────────────────────
// dequeue – POP from FRONT → O(1)
// ─────────────────────────────────────────────────────────────────────────────
    AccessRequest AccessPipeline::dequeue() {
        if (pipeline_.empty()) {
            throw std::underflow_error("Access Pipeline is empty – nothing to dequeue.");
        }
        AccessRequest req = pipeline_.front();   // O(1) front access
        pipeline_.pop();                          // O(1) pop
        ++totalProcessed_;

        printSuccess("Dequeued Request #" + std::to_string(req.reqId) +
                     " [" + reqTypeToString(req.type) +
                     "] | Machine: " + req.machineId +
                     " | Block: " + std::to_string(req.blockId));
        return req;
    }

// ─────────────────────────────────────────────────────────────────────────────
// peek – VIEW FRONT without removing → O(1)
// ─────────────────────────────────────────────────────────────────────────────
    const AccessRequest& AccessPipeline::peek() const {
        if (pipeline_.empty()) {
            throw std::underflow_error("Pipeline is empty.");
        }
        return pipeline_.front();
    }

// ─────────────────────────────────────────────────────────────────────────────
// processAll – drain entire queue → O(R)
// ─────────────────────────────────────────────────────────────────────────────
    std::vector<AccessRequest> AccessPipeline::processAll() {
        std::vector<AccessRequest> processed;
        while (!pipeline_.empty()) {
            processed.push_back(dequeue());
        }
        return processed;
    }

// ─────────────────────────────────────────────────────────────────────────────
// Queries
// ─────────────────────────────────────────────────────────────────────────────
    bool AccessPipeline::isEmpty()          const { return pipeline_.empty(); }
    int  AccessPipeline::getSize()          const { return static_cast<int>(pipeline_.size()); }
    int  AccessPipeline::getTotalProcessed()const { return totalProcessed_; }
    int  AccessPipeline::getMaxCapacity()   const { return maxCapacity_; }

// ─────────────────────────────────────────────────────────────────────────────
// display – O(R) — copy queue to preserve order without modifying original
// ─────────────────────────────────────────────────────────────────────────────
    void AccessPipeline::display() const {
        printHeader("ACCESS PIPELINE  [Queue – FIFO]");
        if (pipeline_.empty()) {
            printInfo("Pipeline is empty.");
            return;
        }

        // Copy queue for display (cannot iterate std::queue directly)
        std::queue<AccessRequest> copy = pipeline_;

        std::cout << Color::BOLD_CYAN
                  << "  FRONT (Next to Process)\n"
                  << Color::RESET;
        printSeparator('-', 60);
        std::cout << Color::BOLD_CYAN
                  << std::left
                  << std::setw(7)  << "ReqID"
                  << std::setw(12) << "Type"
                  << std::setw(14) << "Machine"
                  << std::setw(8)  << "Block"
                  << std::setw(6)  << "Prio"
                  << "Timestamp\n"
                  << Color::RESET;
        printSeparator('-', 70);

        int pos = 1;
        while (!copy.empty()) {
            const AccessRequest& r = copy.front();
            std::string typeColor =
                (r.type == ReqType::WRITE_REQ)      ? Color::RED    :
                (r.type == ReqType::READ_REQ)        ? Color::GREEN  :
                (r.type == ReqType::INVALIDATE_REQ)  ? Color::YELLOW :
                                                        Color::WHITE;

            std::cout << "  " << std::setw(5) << pos++ << " "
                      << typeColor << std::setw(12) << reqTypeToString(r.type) << Color::RESET
                      << std::setw(14) << r.machineId
                      << std::setw(8)  << r.blockId
                      << std::setw(6)  << r.priority
                      << r.timestamp << "\n";
            copy.pop();
        }
        printSeparator('-', 70);
        std::cout << Color::BOLD_CYAN << "  BACK (Last Added)\n" << Color::RESET;
        std::cout << "  Pending: " << pipeline_.size()
                  << " | Processed: " << totalProcessed_ << "\n";
    }

    void AccessPipeline::displayStats() const {
        printSubHeader("Pipeline Statistics");
        std::cout << "  Pending Requests  : " << pipeline_.size()   << "\n"
                  << "  Total Processed   : " << totalProcessed_    << "\n"
                  << "  Max Capacity      : " << maxCapacity_        << "\n"
                  << "  Utilization       : "
                  << (maxCapacity_ > 0 ? (pipeline_.size() * 100 / maxCapacity_) : 0)
                  << "%\n";
    }

// ─────────────────────────────────────────────────────────────────────────────
// Persistence
// ─────────────────────────────────────────────────────────────────────────────
    bool AccessPipeline::saveToFile(const std::string& filename) const {
        std::ofstream f(filename);
        if (!f.is_open()) { printError("Cannot open: " + filename); return false; }
        std::queue<AccessRequest> copy = pipeline_;
        while (!copy.empty()) {
            const AccessRequest& r = copy.front();
            f << r.reqId << "|" << static_cast<int>(r.type) << "|"
              << r.machineId << "|" << r.blockId << "|"
              << r.priority << "|" << r.timestamp << "\n";
            copy.pop();
        }
        f.close();
        printSuccess("Pipeline saved to " + filename);
        return true;
    }

    bool AccessPipeline::loadFromFile(const std::string& filename) {
        std::ifstream f(filename);
        if (!f.is_open()) { printError("Cannot open: " + filename); return false; }
        while (!pipeline_.empty()) pipeline_.pop();
        std::string line;
        while (std::getline(f, line)) {
            if (line.empty()) continue;
            std::istringstream ss(line);
            std::string tok;
            AccessRequest r;
            std::getline(ss, tok, '|'); r.reqId     = std::stoi(tok);
            std::getline(ss, tok, '|'); r.type      = static_cast<ReqType>(std::stoi(tok));
            std::getline(ss, tok, '|'); r.machineId = tok;
            std::getline(ss, tok, '|'); r.blockId   = std::stoi(tok);
            std::getline(ss, tok, '|'); r.priority  = std::stoi(tok);
            std::getline(ss, tok, '|'); r.timestamp = tok;
            pipeline_.push(r);
            if (r.reqId >= nextReqId_) nextReqId_ = r.reqId + 1;
        }
        f.close();
        printSuccess("Pipeline loaded from " + filename);
        return true;
    }

} // namespace CacheSync
