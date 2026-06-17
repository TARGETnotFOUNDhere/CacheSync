/*
 * =============================================================================
 * FILE        : AlignmentController.h
 * MODULE      : Alignment Controller
 * DSA USED    : Binary Search Tree (std::map – self-balancing BST / Red-Black Tree)
 * PURPOSE     : Manage storage partition boundaries, enforce memory alignment,
 *               and answer range queries on address space.
 *
 * WHY BST (std::map):
 *   - Storage partitions are identified by their start address (integer key).
 *   - std::map keeps keys SORTED → range queries are O(log n + K).
 *   - lower_bound(addr) finds the nearest aligned address ≥ addr → O(log n).
 *   - Inorder traversal yields partitions in address order → natural audit.
 *   - unordered_map loses ordering → range queries become O(n).
 *
 * COMPLEXITY:
 *   - insert()       → O(log n)
 *   - search()       → O(log n)
 *   - delete()       → O(log n)
 *   - inorder()      → O(n)
 *   - rangeQuery()   → O(log n + K) where K = matches in range
 *   - findNearest()  → O(log n)  using lower_bound()
 * =============================================================================
 */

#pragma once
#ifndef ALIGNMENT_CONTROLLER_H
#define ALIGNMENT_CONTROLLER_H

#include "../common/types.h"
#include "../common/utils.h"
#include <map>
#include <string>
#include <vector>
#include <iostream>

namespace CacheSync {

// ─────────────────────────────────────────────────────────────────────────────
// DATA MODEL: PartitionRecord
// ─────────────────────────────────────────────────────────────────────────────
    struct PartitionRecord {
        int           startAddress;   // BST key — partition start offset
        int           endAddress;     // Partition end offset
        int           size;           // Size in bytes
        int           alignment;      // Alignment requirement (e.g., 4096)
        PartitionType type;           // PRIMARY / SECONDARY / CACHE_REGION / SWAP_SPACE
        std::string   machineId;      // Machine this partition belongs to
        std::string   label;          // Human-readable name
        bool          isAligned;      // Whether start address satisfies alignment
        std::string   createdAt;      // Creation timestamp

        PartitionRecord()
            : startAddress(0), endAddress(0), size(0), alignment(4096),
              type(PartitionType::PRIMARY), isAligned(false) {
            createdAt = getCurrentTimestamp();
        }

        PartitionRecord(int start, int end, int align, PartitionType t,
                        const std::string& machine, const std::string& lbl)
            : startAddress(start), endAddress(end),
              size(end - start), alignment(align), type(t),
              machineId(machine), label(lbl) {
            isAligned  = (start % align == 0);
            createdAt  = getCurrentTimestamp();
        }
    };

// ─────────────────────────────────────────────────────────────────────────────
// CLASS: AlignmentController
// ─────────────────────────────────────────────────────────────────────────────
    class AlignmentController {
    private:
        // KEY DSA: BST (std::map) — startAddress → PartitionRecord
        // std::map is a Red-Black Tree internally → guaranteed O(log n)
        std::map<int, PartitionRecord> bst_;

    public:
        AlignmentController()  = default;
        ~AlignmentController() = default;

        // ── Core BST Operations ───────────────────────────────────────────────

        /**
         * insertPartition – Insert a new partition. O(log n).
         * BST maintains sorted order by startAddress automatically.
         */
        bool insertPartition(int startAddr, int endAddr, int alignment,
                              PartitionType type, const std::string& machineId,
                              const std::string& label);

        /**
         * searchPartition – Find partition starting at exactly `startAddr`. O(log n).
         */
        PartitionRecord* searchPartition(int startAddr);

        /**
         * deletePartition – Remove a partition by start address. O(log n).
         */
        bool deletePartition(int startAddr);

        /**
         * findNearestAligned – Find the smallest start address ≥ `addr` that
         * satisfies the given alignment. Uses lower_bound(). O(log n).
         * KEY BST ADVANTAGE: only possible because map is sorted.
         */
        int findNearestAligned(int addr, int alignment) const;

        /**
         * isAddressAligned – Check if a given address is alignment-valid.
         * Time: O(1)
         */
        bool isAddressAligned(int addr, int alignment) const;

        /**
         * rangeQuery – Find all partitions whose startAddress is in [lo, hi].
         * Uses lower_bound() + iteration. O(log n + K).
         * KEY BST ADVANTAGE: impossible to do efficiently with hash table.
         */
        std::vector<PartitionRecord> rangeQuery(int lo, int hi) const;

        // ── Traversal ─────────────────────────────────────────────────────────

        /**
         * inorderTraversal – Visits all partitions in ascending address order.
         * O(n) — natural BST inorder traversal.
         */
        void inorderTraversal() const;

        // ── Queries ───────────────────────────────────────────────────────────
        int  getPartitionCount()  const;
        bool hasOverlap(int startAddr, int endAddr) const;
        int  getTotalPartitionedSpace() const;

        // ── Display ───────────────────────────────────────────────────────────
        void display()       const;
        void displayStats()  const;

        // ── Persistence ───────────────────────────────────────────────────────
        bool saveToFile(const std::string& filename)  const;
        bool loadFromFile(const std::string& filename);
    };

} // namespace CacheSync

#endif // ALIGNMENT_CONTROLLER_H
