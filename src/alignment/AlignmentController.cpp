/*
 * =============================================================================
 * FILE        : AlignmentController.cpp
 * MODULE      : Alignment Controller
 * DSA         : Binary Search Tree (std::map<int, PartitionRecord>)
 *
 * KEY BST OPERATIONS DEMONSTRATED:
 *   insert: map::operator[] / map::insert        → O(log n) tree insert
 *   search: map::find(key)                        → O(log n) BST lookup
 *   delete: map::erase(key)                       → O(log n) tree delete
 *   inorder: iterate map in order (auto-sorted)   → O(n)
 *   range:  map::lower_bound + map::upper_bound   → O(log n + K)
 * =============================================================================
 */

#include "../../include/alignment/AlignmentController.h"
#include <fstream>
#include <sstream>
#include <iomanip>

namespace CacheSync {

// ─────────────────────────────────────────────────────────────────────────────
// insertPartition – BST INSERT → O(log n)
// ─────────────────────────────────────────────────────────────────────────────
    bool AlignmentController::insertPartition(int startAddr, int endAddr,
                                               int alignment,
                                               PartitionType type,
                                               const std::string& machineId,
                                               const std::string& label) {
        if (startAddr < 0 || endAddr <= startAddr) {
            printError("Invalid address range: [" + std::to_string(startAddr) +
                       ", " + std::to_string(endAddr) + "]");
            return false;
        }
        if (alignment <= 0 || (alignment & (alignment - 1)) != 0) {
            printError("Alignment must be a positive power of 2.");
            return false;
        }
        if (bst_.count(startAddr)) {
            printWarning("Partition at 0x" +
                          std::to_string(startAddr) + " already exists.");
            return false;
        }
        if (hasOverlap(startAddr, endAddr)) {
            printError("Partition overlaps with an existing partition.");
            return false;
        }

        PartitionRecord rec(startAddr, endAddr, alignment, type, machineId, label);
        bst_[startAddr] = rec;   // O(log n) BST insert

        std::string alignStatus = rec.isAligned ?
            Color::GREEN + "ALIGNED" + Color::RESET :
            Color::RED   + "MISALIGNED" + Color::RESET;

        printSuccess("Partition inserted: [0x" + std::to_string(startAddr) +
                     " – 0x" + std::to_string(endAddr) + "]" +
                     " Size: " + std::to_string(rec.size) + "B" +
                     " | " + alignStatus);
        return true;
    }

// ─────────────────────────────────────────────────────────────────────────────
// searchPartition – BST SEARCH → O(log n)
// ─────────────────────────────────────────────────────────────────────────────
    PartitionRecord* AlignmentController::searchPartition(int startAddr) {
        auto it = bst_.find(startAddr);   // O(log n) BST find
        if (it == bst_.end()) {
            printError("Partition at 0x" + std::to_string(startAddr) + " not found.");
            return nullptr;
        }
        return &(it->second);
    }

// ─────────────────────────────────────────────────────────────────────────────
// deletePartition – BST DELETE → O(log n)
// ─────────────────────────────────────────────────────────────────────────────
    bool AlignmentController::deletePartition(int startAddr) {
        auto it = bst_.find(startAddr);
        if (it == bst_.end()) {
            printError("Partition at 0x" + std::to_string(startAddr) + " not found.");
            return false;
        }
        bst_.erase(it);    // O(log n) BST erase
        printSuccess("Partition at 0x" + std::to_string(startAddr) + " deleted.");
        return true;
    }

// ─────────────────────────────────────────────────────────────────────────────
// findNearestAligned – lower_bound() → O(log n)
//
// KEY OPERATION: lower_bound returns an iterator to the first key ≥ addr.
// This is only efficient because std::map keeps keys SORTED.
// An unordered_map cannot perform this operation in better than O(n).
// ─────────────────────────────────────────────────────────────────────────────
    int AlignmentController::findNearestAligned(int addr, int alignment) const {
        if (alignment <= 0) return -1;

        // Round addr up to the next multiple of alignment
        int alignedAddr = addr;
        if (addr % alignment != 0) {
            alignedAddr = ((addr / alignment) + 1) * alignment;
        }

        // Use BST lower_bound to find first partition at or after alignedAddr
        auto it = bst_.lower_bound(alignedAddr);   // O(log n)

        if (it == bst_.end()) {
            std::cout << "  Nearest aligned address: 0x"
                      << std::hex << alignedAddr << std::dec
                      << " (no partition at or beyond this address)\n";
        } else {
            std::cout << "  Nearest aligned partition: 0x"
                      << std::hex << it->first << std::dec
                      << " (Label: " << it->second.label << ")\n";
        }
        return alignedAddr;
    }

// ─────────────────────────────────────────────────────────────────────────────
// isAddressAligned – O(1)
// ─────────────────────────────────────────────────────────────────────────────
    bool AlignmentController::isAddressAligned(int addr, int alignment) const {
        if (alignment <= 0) return false;
        bool aligned = (addr % alignment == 0);
        std::cout << "  Address 0x" << std::hex << addr << std::dec
                  << " with alignment " << alignment << ": "
                  << (aligned ? Color::GREEN + "ALIGNED" : Color::RED + "MISALIGNED")
                  << Color::RESET << "\n";
        return aligned;
    }

// ─────────────────────────────────────────────────────────────────────────────
// rangeQuery – lower_bound + upper_bound → O(log n + K)
//
// KEY OPERATION: find all partitions whose startAddress ∈ [lo, hi].
// lower_bound(lo) → first key ≥ lo
// upper_bound(hi) → first key > hi
// Iterate between the two iterators: O(K) where K = results found.
// ─────────────────────────────────────────────────────────────────────────────
    std::vector<PartitionRecord> AlignmentController::rangeQuery(int lo, int hi) const {
        std::vector<PartitionRecord> results;

        auto start = bst_.lower_bound(lo);   // O(log n) — first key ≥ lo
        auto end   = bst_.upper_bound(hi);   // O(log n) — first key > hi

        for (auto it = start; it != end; ++it) {   // O(K) iteration
            results.push_back(it->second);
        }
        return results;
    }

// ─────────────────────────────────────────────────────────────────────────────
// inorderTraversal – O(n)
// std::map already stores keys in sorted (ascending) order.
// Iterating it gives inorder traversal of the underlying BST — for free.
// ─────────────────────────────────────────────────────────────────────────────
    void AlignmentController::inorderTraversal() const {
        printSubHeader("BST Inorder Traversal – Partitions by Start Address");
        if (bst_.empty()) { printInfo("No partitions."); return; }

        std::cout << Color::YELLOW
                  << "  Inorder (ascending address order):\n"
                  << Color::RESET;

        int prev = -1;
        for (const auto& [addr, rec] : bst_) {   // auto-sorted by key → inorder
            std::cout << "  0x" << std::hex << std::setw(8) << addr << std::dec
                      << " → " << rec.label
                      << " [" << rec.size << "B, "
                      << partitionTypeToString(rec.type) << "]";
            if (prev != -1)
                std::cout << "  gap=" << (addr - prev) << "B";
            std::cout << "\n";
            prev = rec.endAddress;
        }
    }

// ─────────────────────────────────────────────────────────────────────────────
// Queries
// ─────────────────────────────────────────────────────────────────────────────
    int AlignmentController::getPartitionCount() const {
        return static_cast<int>(bst_.size());
    }

    bool AlignmentController::hasOverlap(int startAddr, int endAddr) const {
        // Check if any existing partition overlaps [startAddr, endAddr)
        if (bst_.empty()) return false;
        auto it = bst_.lower_bound(startAddr);

        // Check the partition before (it might extend into our range)
        if (it != bst_.begin()) {
            --it;
            if (it->second.endAddress > startAddr) return true;
            ++it;
        }
        // Check the partition at or after (it might start before our end)
        if (it != bst_.end() && it->first < endAddr) return true;
        return false;
    }

    int AlignmentController::getTotalPartitionedSpace() const {
        int total = 0;
        for (const auto& [_, rec] : bst_) total += rec.size;
        return total;
    }

// ─────────────────────────────────────────────────────────────────────────────
// display – O(n)
// ─────────────────────────────────────────────────────────────────────────────
    void AlignmentController::display() const {
        printHeader("ALIGNMENT CONTROLLER  [Binary Search Tree]");
        if (bst_.empty()) { printInfo("No partitions defined."); return; }

        std::cout << Color::BOLD_CYAN
                  << std::left
                  << std::setw(12) << "Start Addr"
                  << std::setw(12) << "End Addr"
                  << std::setw(10) << "Size(B)"
                  << std::setw(10) << "Align"
                  << std::setw(14) << "Type"
                  << std::setw(12) << "Machine"
                  << std::setw(8)  << "Status"
                  << "Label\n"
                  << Color::RESET;
        printSeparator('-', 85);

        for (const auto& [addr, rec] : bst_) {
            std::string status = rec.isAligned ?
                Color::GREEN + "OK" + Color::RESET :
                Color::RED   + "BAD" + Color::RESET;

            std::cout << std::left
                      << "0x" << std::setw(10) << std::hex << addr << std::dec
                      << "0x" << std::setw(10) << std::hex << rec.endAddress << std::dec
                      << std::setw(10) << rec.size
                      << std::setw(10) << rec.alignment
                      << std::setw(14) << partitionTypeToString(rec.type)
                      << std::setw(12) << rec.machineId
                      << std::setw(8)  << status
                      << rec.label << "\n";
        }
        printSeparator('-', 85);
        std::cout << "  Total partitions: " << bst_.size()
                  << "  |  Total space: " << getTotalPartitionedSpace() << " bytes\n";
    }

    void AlignmentController::displayStats() const {
        printSubHeader("Alignment Controller Statistics");
        int aligned = 0;
        for (const auto& [_, rec] : bst_) if (rec.isAligned) ++aligned;
        std::cout << "  Total Partitions  : " << bst_.size()       << "\n"
                  << "  Aligned           : " << aligned            << "\n"
                  << "  Misaligned        : " << (bst_.size() - aligned) << "\n"
                  << "  Total Space       : " << getTotalPartitionedSpace() << " bytes\n";
    }

// ─────────────────────────────────────────────────────────────────────────────
// Persistence
// ─────────────────────────────────────────────────────────────────────────────
    bool AlignmentController::saveToFile(const std::string& filename) const {
        std::ofstream f(filename);
        if (!f.is_open()) { printError("Cannot open: " + filename); return false; }
        for (const auto& [_, rec] : bst_) {
            f << rec.startAddress << "|" << rec.endAddress << "|"
              << rec.alignment << "|" << static_cast<int>(rec.type) << "|"
              << rec.machineId << "|" << rec.label << "\n";
        }
        f.close();
        printSuccess("Partitions saved to " + filename);
        return true;
    }

    bool AlignmentController::loadFromFile(const std::string& filename) {
        std::ifstream f(filename);
        if (!f.is_open()) { printError("Cannot open: " + filename); return false; }
        bst_.clear();
        std::string line;
        while (std::getline(f, line)) {
            if (line.empty()) continue;
            std::istringstream ss(line);
            std::string tok;
            PartitionRecord rec;
            std::getline(ss, tok, '|'); rec.startAddress = std::stoi(tok);
            std::getline(ss, tok, '|'); rec.endAddress   = std::stoi(tok);
            std::getline(ss, tok, '|'); rec.alignment    = std::stoi(tok);
            std::getline(ss, tok, '|'); rec.type         = static_cast<PartitionType>(std::stoi(tok));
            std::getline(ss, tok, '|'); rec.machineId    = tok;
            std::getline(ss, tok, '|'); rec.label        = tok;
            rec.size      = rec.endAddress - rec.startAddress;
            rec.isAligned = (rec.startAddress % rec.alignment == 0);
            bst_[rec.startAddress] = rec;
        }
        f.close();
        printSuccess("Partitions loaded from " + filename);
        return true;
    }

} // namespace CacheSync
