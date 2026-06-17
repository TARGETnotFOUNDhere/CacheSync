/*
 * =============================================================================
 * FILE        : HistoryLog.cpp
 * MODULE      : History Log
 * DSA         : Doubly Linked List (manual implementation)
 *
 * KEY DEMONSTRATION:
 *   Every node has PREV and NEXT pointers.
 *   Append to tail: O(1)  — no traversal needed.
 *   Backward print: O(L)  — follow prev pointers from tail.
 *   Arbitrary delete: O(1) — relink neighbors, free node.
 * =============================================================================
 */

#include "../../include/log/HistoryLog.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <stdexcept>

namespace CacheSync {

// ─────────────────────────────────────────────────────────────────────────────
// Constructor / Destructor
// ─────────────────────────────────────────────────────────────────────────────
    HistoryLog::HistoryLog()
        : head_(nullptr), tail_(nullptr), size_(0), nextLogId_(1) {}

    HistoryLog::~HistoryLog() {
        // Walk forward and delete every node — prevent memory leaks
        LogNode* curr = head_;
        while (curr != nullptr) {
            LogNode* nxt = curr->next;
            delete curr;
            curr = nxt;
        }
    }

// ─────────────────────────────────────────────────────────────────────────────
// appendLog – TAIL INSERT → O(1)
// This is the core DLL insert operation: update tail_->next and tail_ pointer.
// ─────────────────────────────────────────────────────────────────────────────
    void HistoryLog::appendLog(OpType op, const std::string& machineId,
                                int blockId, const std::string& oldState,
                                const std::string& newState,
                                const std::string& details) {
        LogEntry entry(nextLogId_++, op, machineId, blockId,
                       oldState, newState, details);
        LogNode* node = new LogNode(entry);

        if (tail_ == nullptr) {
            // List is empty: new node is both head and tail
            head_ = tail_ = node;
        } else {
            // Tail insert: link new node after current tail
            node->prev  = tail_;   // new node's prev → old tail
            tail_->next = node;    // old tail's next → new node
            tail_       = node;    // update tail pointer
        }
        ++size_;

        // Auto-prune if log exceeds max capacity
        if (size_ > MAX_LOG_ENTRIES) {
            removeFirst();
        }
    }

// ─────────────────────────────────────────────────────────────────────────────
// removeFirst – HEAD DELETE → O(1)
// ─────────────────────────────────────────────────────────────────────────────
    bool HistoryLog::removeFirst() {
        if (head_ == nullptr) return false;
        LogNode* old = head_;
        head_        = head_->next;   // advance head
        if (head_ != nullptr) head_->prev = nullptr;   // unlink back pointer
        else                  tail_ = nullptr;          // list is now empty
        delete old;
        --size_;
        return true;
    }

// ─────────────────────────────────────────────────────────────────────────────
// removeLast – TAIL DELETE → O(1)
// ─────────────────────────────────────────────────────────────────────────────
    bool HistoryLog::removeLast() {
        if (tail_ == nullptr) return false;
        LogNode* old = tail_;
        tail_        = tail_->prev;    // retreat tail
        if (tail_ != nullptr) tail_->next = nullptr;   // unlink forward pointer
        else                  head_ = nullptr;          // list is now empty
        delete old;
        --size_;
        return true;
    }

// ─────────────────────────────────────────────────────────────────────────────
// removeById – ARBITRARY DELETE → O(L) search + O(1) delete
// This demonstrates the advantage of DLL: once found, relinking is O(1).
// ─────────────────────────────────────────────────────────────────────────────
    bool HistoryLog::removeById(int logId) {
        LogNode* curr = head_;
        while (curr != nullptr) {
            if (curr->data.logId == logId) {
                // Relink neighbors — the core DLL delete operation
                if (curr->prev) curr->prev->next = curr->next;
                else            head_            = curr->next;
                if (curr->next) curr->next->prev = curr->prev;
                else            tail_            = curr->prev;
                delete curr;
                --size_;
                printSuccess("Log entry #" + std::to_string(logId) + " removed.");
                return true;
            }
            curr = curr->next;
        }
        printError("Log entry #" + std::to_string(logId) + " not found.");
        return false;
    }

// ─────────────────────────────────────────────────────────────────────────────
// traverseForward – HEAD → TAIL, O(L)
// ─────────────────────────────────────────────────────────────────────────────
    void HistoryLog::traverseForward() const {
        printHeader("HISTORY LOG – Forward Traversal  [Doubly Linked List]");
        if (head_ == nullptr) { printInfo("Log is empty."); return; }

        std::cout << Color::YELLOW
                  << "  HEAD  →  Oldest Entry\n"
                  << Color::RESET;
        LogNode* curr = head_;
        while (curr != nullptr) {
            printEntry(curr->data);
            if (curr->next) std::cout << "    ↓\n";
            curr = curr->next;
        }
        std::cout << Color::YELLOW
                  << "  TAIL  →  Newest Entry\n"
                  << Color::RESET;
        printSeparator();
        std::cout << "  Total entries: " << size_ << "\n";
    }

// ─────────────────────────────────────────────────────────────────────────────
// traverseBackward – TAIL → HEAD, O(L)
// This is ONLY possible because every node has a PREV pointer.
// ─────────────────────────────────────────────────────────────────────────────
    void HistoryLog::traverseBackward() const {
        printHeader("HISTORY LOG – Backward Traversal  [Doubly Linked List]");
        if (tail_ == nullptr) { printInfo("Log is empty."); return; }

        std::cout << Color::YELLOW
                  << "  TAIL  →  Newest Entry (Rollback Start)\n"
                  << Color::RESET;
        LogNode* curr = tail_;
        while (curr != nullptr) {
            printEntry(curr->data);
            if (curr->prev) std::cout << "    ↑\n";
            curr = curr->prev;    // Follow PREV pointer — key DLL operation
        }
        std::cout << Color::YELLOW
                  << "  HEAD  →  Oldest Entry\n"
                  << Color::RESET;
    }

// ─────────────────────────────────────────────────────────────────────────────
// printRecent – Last N entries via backward traversal, O(N)
// ─────────────────────────────────────────────────────────────────────────────
    void HistoryLog::printRecent(int n) const {
        printSubHeader("Recent " + std::to_string(n) + " Log Entries");
        if (tail_ == nullptr) { printInfo("Log is empty."); return; }

        LogNode* curr = tail_;
        int count = 0;
        while (curr != nullptr && count < n) {
            printEntry(curr->data);
            curr = curr->prev;
            ++count;
        }
    }

// ─────────────────────────────────────────────────────────────────────────────
// Search Operations – O(L)
// ─────────────────────────────────────────────────────────────────────────────
    void HistoryLog::searchByBlock(int blockId) const {
        printSubHeader("Log Search – Block ID: " + std::to_string(blockId));
        int found = 0;
        LogNode* curr = head_;
        while (curr != nullptr) {
            if (curr->data.blockId == blockId) {
                printEntry(curr->data);
                ++found;
            }
            curr = curr->next;
        }
        if (found == 0) printInfo("No log entries for block " + std::to_string(blockId));
        else std::cout << "  Found " << found << " entries.\n";
    }

    void HistoryLog::searchByMachine(const std::string& machineId) const {
        printSubHeader("Log Search – Machine: " + machineId);
        int found = 0;
        LogNode* curr = head_;
        while (curr != nullptr) {
            if (curr->data.machineId == machineId) {
                printEntry(curr->data);
                ++found;
            }
            curr = curr->next;
        }
        if (found == 0) printInfo("No log entries for machine " + machineId);
        else std::cout << "  Found " << found << " entries.\n";
    }

    void HistoryLog::searchByOperation(OpType op) const {
        printSubHeader("Log Search – Operation: " + opTypeToString(op));
        int found = 0;
        LogNode* curr = head_;
        while (curr != nullptr) {
            if (curr->data.operation == op) {
                printEntry(curr->data);
                ++found;
            }
            curr = curr->next;
        }
        if (found == 0) printInfo("No entries for this operation type.");
        else std::cout << "  Found " << found << " entries.\n";
    }

// ─────────────────────────────────────────────────────────────────────────────
// display – same as traverseForward, clean alias
// ─────────────────────────────────────────────────────────────────────────────
    void HistoryLog::display() const {
        traverseForward();
    }

    void HistoryLog::displayStats() const {
        printSubHeader("History Log Statistics");
        std::cout << "  Total Entries     : " << size_ << "\n"
                  << "  Max Capacity      : " << MAX_LOG_ENTRIES << "\n"
                  << "  Oldest Entry ID   : " << (head_ ? head_->data.logId : 0) << "\n"
                  << "  Newest Entry ID   : " << (tail_ ? tail_->data.logId : 0) << "\n";
    }

// ─────────────────────────────────────────────────────────────────────────────
// Private Helper: printEntry
// ─────────────────────────────────────────────────────────────────────────────
    void HistoryLog::printEntry(const LogEntry& e) const {
        std::string opColor =
            (e.operation == OpType::WRITE)      ? Color::RED    :
            (e.operation == OpType::READ)        ? Color::GREEN  :
            (e.operation == OpType::INVALIDATE)  ? Color::YELLOW :
            (e.operation == OpType::EVICT)       ? Color::MAGENTA:
                                                    Color::WHITE;

        std::cout << "  [" << Color::CYAN << std::setw(4) << e.logId << Color::RESET << "] "
                  << opColor << std::setw(12) << opTypeToString(e.operation) << Color::RESET
                  << " | Machine: " << std::setw(12) << e.machineId
                  << " | Block: "   << std::setw(5)  << e.blockId
                  << " | " << std::setw(10) << e.oldState
                  << " → " << std::setw(10) << e.newState
                  << " | " << e.timestamp;
        if (!e.details.empty()) std::cout << " | " << e.details;
        std::cout << "\n";
    }

// ─────────────────────────────────────────────────────────────────────────────
// Persistence
// ─────────────────────────────────────────────────────────────────────────────
    bool HistoryLog::saveToFile(const std::string& filename) const {
        std::ofstream f(filename);
        if (!f.is_open()) { printError("Cannot open: " + filename); return false; }
        LogNode* curr = head_;
        while (curr != nullptr) {
            const LogEntry& e = curr->data;
            f << e.logId << "|" << static_cast<int>(e.operation) << "|"
              << e.machineId << "|" << e.blockId << "|"
              << e.oldState << "|" << e.newState << "|"
              << e.timestamp << "|" << e.details << "\n";
            curr = curr->next;
        }
        f.close();
        printSuccess("History log saved to " + filename);
        return true;
    }

    bool HistoryLog::loadFromFile(const std::string& filename) {
        std::ifstream f(filename);
        if (!f.is_open()) { printError("Cannot open: " + filename); return false; }

        // Clear existing list
        while (head_) removeFirst();
        nextLogId_ = 1;

        std::string line;
        while (std::getline(f, line)) {
            if (line.empty()) continue;
            std::istringstream ss(line);
            std::string tok;
            LogEntry e;
            std::getline(ss, tok, '|'); e.logId     = std::stoi(tok);
            std::getline(ss, tok, '|'); e.operation = static_cast<OpType>(std::stoi(tok));
            std::getline(ss, tok, '|'); e.machineId = tok;
            std::getline(ss, tok, '|'); e.blockId   = std::stoi(tok);
            std::getline(ss, tok, '|'); e.oldState  = tok;
            std::getline(ss, tok, '|'); e.newState  = tok;
            std::getline(ss, tok, '|'); e.timestamp = tok;
            std::getline(ss, tok, '|'); e.details   = tok;

            LogNode* node = new LogNode(e);
            if (!tail_) { head_ = tail_ = node; }
            else { node->prev = tail_; tail_->next = node; tail_ = node; }
            ++size_;
            if (e.logId >= nextLogId_) nextLogId_ = e.logId + 1;
        }
        f.close();
        printSuccess("History log loaded from " + filename);
        return true;
    }

} // namespace CacheSync
