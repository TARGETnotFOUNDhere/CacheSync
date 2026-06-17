/*
 * =============================================================================
 * FILE        : PageSorter.h
 * MODULE      : Page Sorter
 * DSA USED    : Heap Sort (in-place, max-heap based)
 * PURPOSE     : Sort cache blocks by access frequency to identify eviction
 *               candidates (least frequently used pages sorted to front).
 *
 * WHY HEAP SORT:
 *   - In-place: O(1) extra space → memory-efficient for cache management.
 *   - O(n log n) worst-case guaranteed → no Quicksort worst-case O(n²) risk.
 *   - Building the heap reveals top-K most/least active pages in O(K log n).
 *   - Demonstrates heap construction step-by-step (examinable).
 *
 * ALGORITHM STEPS:
 *   Phase 1 – Build Max Heap: heapify from n/2 downward. O(n).
 *   Phase 2 – Extract Max:    swap root with last, reduce size, heapify. O(n log n).
 *   Result: array sorted in ascending order of accessFreq
 *           → least-used pages are at the front (eviction candidates).
 *
 * COMPLEXITY:
 *   - heapSort()     → O(n log n) time,  O(1) space
 *   - buildMaxHeap() → O(n) time
 *   - heapify()      → O(log n) time
 *   - getTopK()      → O(K log n) time
 * =============================================================================
 */

#pragma once
#ifndef PAGE_SORTER_H
#define PAGE_SORTER_H

#include "../common/types.h"
#include "../common/utils.h"
#include "../directory/DistributionDirectory.h"
#include <vector>
#include <string>
#include <iostream>

namespace CacheSync {

// ─────────────────────────────────────────────────────────────────────────────
// DATA MODEL: PageRecord (lightweight copy for sorting)
// ─────────────────────────────────────────────────────────────────────────────
    struct PageRecord {
        int         blockId;
        int         accessFreq;
        std::string ownerId;
        PageState   state;
        int         version;

        PageRecord() : blockId(-1), accessFreq(0), state(PageState::INVALID), version(0) {}

        PageRecord(int id, int freq, const std::string& owner,
                   PageState s, int ver)
            : blockId(id), accessFreq(freq), ownerId(owner),
              state(s), version(ver) {}

        // Comparison for heap: higher frequency = higher priority
        bool operator<(const PageRecord& other) const {
            return accessFreq < other.accessFreq;
        }
        bool operator>(const PageRecord& other) const {
            return accessFreq > other.accessFreq;
        }
    };

// ─────────────────────────────────────────────────────────────────────────────
// CLASS: PageSorter
// ─────────────────────────────────────────────────────────────────────────────
    class PageSorter {
    private:
        std::vector<PageRecord> pages_;    // Working array for heap sort
        bool verbose_;                     // Show step-by-step heap construction

        // ── Internal Heap Helpers ─────────────────────────────────────────────

        /**
         * heapify – Restore max-heap property at index i. O(log n).
         * Core recursive subroutine of heap sort.
         */
        void heapify(std::vector<PageRecord>& arr, int n, int i);

        /**
         * buildMaxHeap – Convert unsorted array into a max-heap. O(n).
         * Calls heapify from n/2-1 down to 0 (Floyd's algorithm).
         */
        void buildMaxHeap(std::vector<PageRecord>& arr);

        void printHeapState(const std::vector<PageRecord>& arr, int heapSize,
                            int step) const;

    public:
        explicit PageSorter(bool verbose = false);
        ~PageSorter() = default;

        // ── Load Data ─────────────────────────────────────────────────────────

        /**
         * loadFromDirectory – Pull all blocks from the distribution directory.
         * Time: O(P)
         */
        void loadFromDirectory(const DistributionDirectory& dir);

        /**
         * addPage – Manually add a page record.
         * Time: O(1)
         */
        void addPage(int blockId, int accessFreq, const std::string& ownerId,
                     PageState state, int version);

        // ── Sorting Operations ────────────────────────────────────────────────

        /**
         * heapSort – Sort pages by accessFreq ascending (eviction candidates first).
         * Shows complete heap construction if verbose=true.
         * Time: O(n log n)   Space: O(1)
         */
        void heapSort();

        /**
         * heapSortDescending – Sort pages by accessFreq descending (hottest first).
         * Time: O(n log n)   Space: O(1)
         */
        void heapSortDescending();

        /**
         * getTopKEvictionCandidates – Return K least-accessed pages.
         * Uses min-heap (priority_queue) approach.
         * Time: O(K log n)
         */
        std::vector<PageRecord> getTopKEvictionCandidates(int k);

        /**
         * getTopKHotPages – Return K most-accessed pages.
         * Time: O(K log n)
         */
        std::vector<PageRecord> getTopKHotPages(int k);

        // ── Display ───────────────────────────────────────────────────────────
        void display()            const;
        void displayRanking()     const;   // Numbered rank list
        void setVerbose(bool v)         { verbose_ = v; }
        int  getPageCount()       const { return static_cast<int>(pages_.size()); }

        // ── Persistence ───────────────────────────────────────────────────────
        bool saveToFile(const std::string& filename)  const;
        bool loadFromFile(const std::string& filename);
    };

} // namespace CacheSync

#endif // PAGE_SORTER_H
