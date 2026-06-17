/*
 * =============================================================================
 * FILE        : DistributionDirectory.h
 * MODULE      : Distribution Directory
 * DSA USED    : Hash Table (std::unordered_map)
 * PURPOSE     : Maps cache block IDs to their cluster node ownership,
 *               sharing state, and version metadata.
 *
 * WHY HASH TABLE:
 *   - O(1) average-case lookup, insert, delete for every cache operation.
 *   - Page IDs are integers → minimal hash collision with default hash.
 *   - Resizes dynamically → no pre-allocation needed.
 *   - Real NUMA systems use exactly this structure for directory controllers.
 *
 * COMPLEXITY:
 *   - lookup()  → O(1) average
 *   - insert()  → O(1) average
 *   - remove()  → O(1) average
 *   - display() → O(P) where P = number of pages
 * =============================================================================
 */

#pragma once
#ifndef DISTRIBUTION_DIRECTORY_H
#define DISTRIBUTION_DIRECTORY_H

#include "../common/types.h"
#include "../common/utils.h"
#include <unordered_map>
#include <unordered_set>
#include <string>
#include <vector>
#include <iostream>
#include <stdexcept>

namespace CacheSync {

// ─────────────────────────────────────────────────────────────────────────────
// DATA MODEL: CacheBlock
// Represents one entry in the distribution directory.
// ─────────────────────────────────────────────────────────────────────────────
    struct CacheBlock {
        int                             blockId;        // Unique block identifier
        std::string                     ownerId;        // Machine holding exclusive/modified copy
        std::unordered_set<std::string> sharers;        // All machines with shared copies
        PageState                       state;          // INVALID / SHARED / EXCLUSIVE / MODIFIED
        int                             version;        // Increments on every write
        int                             accessFreq;     // Number of accesses (for Page Sorter)
        std::string                     lastAccessed;   // Timestamp of last access
        int                             size;           // Block size in bytes

        CacheBlock()
            : blockId(-1), ownerId(""), state(PageState::INVALID),
              version(0), accessFreq(0), size(BLOCK_SIZE) {
            lastAccessed = getCurrentTimestamp();
        }

        CacheBlock(int id, const std::string& owner, int blockSize = BLOCK_SIZE)
            : blockId(id), ownerId(owner), state(PageState::EXCLUSIVE),
              version(1), accessFreq(1), size(blockSize) {
            lastAccessed = getCurrentTimestamp();
        }
    };

// ─────────────────────────────────────────────────────────────────────────────
// CLASS: DistributionDirectory
// ─────────────────────────────────────────────────────────────────────────────
    class DistributionDirectory {
    private:
        // KEY DSA: Hash Table mapping blockId → CacheBlock metadata
        std::unordered_map<int, CacheBlock> directory_;

        int totalBlocks_;
        int totalAccessCount_;

    public:
        // ── Constructor / Destructor ──────────────────────────────────────────
        DistributionDirectory();
        ~DistributionDirectory() = default;

        // ── Core CRUD Operations ──────────────────────────────────────────────

        /**
         * addBlock – Inserts a new cache block into the directory.
         * Time: O(1) average   Space: O(1)
         */
        bool addBlock(int blockId, const std::string& ownerId,
                      int blockSize = BLOCK_SIZE);

        /**
         * removeBlock – Removes a cache block from the directory.
         * Time: O(1) average   Space: O(1)
         */
        bool removeBlock(int blockId);

        /**
         * lookupBlock – Returns pointer to block entry, nullptr if not found.
         * Time: O(1) average   Space: O(1)
         */
        CacheBlock* lookupBlock(int blockId);

        /**
         * updateBlockState – Changes the coherence state of a block.
         * Time: O(1) average   Space: O(1)
         */
        bool updateBlockState(int blockId, PageState newState,
                              const std::string& newOwner = "");

        /**
         * addSharer – Adds a machine to the sharer set of a block.
         * Time: O(1) average   Space: O(1)
         */
        bool addSharer(int blockId, const std::string& machineId);

        /**
         * removeSharer – Removes a machine from the sharer set.
         * Time: O(1) average   Space: O(1)
         */
        bool removeSharer(int blockId, const std::string& machineId);

        /**
         * invalidateBlock – Sets block state to INVALID and clears sharers.
         * Called during write coherence protocol.
         * Time: O(S) where S = number of sharers
         */
        bool invalidateBlock(int blockId);

        /**
         * incrementAccess – Increments the access frequency counter.
         * Time: O(1) average
         */
        bool incrementAccess(int blockId);

        // ── Query Operations ──────────────────────────────────────────────────

        bool        exists(int blockId) const;
        int         getSize()          const;
        int         getTotalAccesses() const;
        std::string getMostActiveBlock() const;

        /**
         * getAllBlocks – Returns a copy of all blocks (for PageSorter).
         * Time: O(P)   Space: O(P)
         */
        std::vector<CacheBlock> getAllBlocks() const;

        /**
         * getSharers – Returns the sharer set for a given block.
         * Time: O(1) average
         */
        std::vector<std::string> getSharers(int blockId) const;

        // ── Display ───────────────────────────────────────────────────────────

        void display()         const;
        void displayBlock(int blockId) const;
        void displayStats()    const;

        // ── Persistence ───────────────────────────────────────────────────────
        bool saveToFile(const std::string& filename) const;
        bool loadFromFile(const std::string& filename);
    };

} // namespace CacheSync

#endif // DISTRIBUTION_DIRECTORY_H
