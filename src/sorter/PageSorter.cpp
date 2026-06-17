/*
 * =============================================================================
 * FILE        : PageSorter.cpp
 * MODULE      : Page Sorter
 * DSA         : Heap Sort (manual implementation with step-by-step trace)
 *
 * KEY CONCEPTS DEMONSTRATED:
 *   1. heapify()     – Maintains max-heap property recursively.
 *   2. buildMaxHeap()– Floyd's O(n) heap construction.
 *   3. heapSort()    – Extract-max loop: O(n log n) total.
 *   4. Verbose mode  – Shows heap array state after every step.
 * =============================================================================
 */

#include "../../include/sorter/PageSorter.h"
#include <algorithm>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <queue>

namespace CacheSync {

    PageSorter::PageSorter(bool verbose) : verbose_(verbose) {}

// ─────────────────────────────────────────────────────────────────────────────
// heapify – Sift down to restore max-heap property. O(log n).
//
// ALGORITHM:
//   Given node at index i in array of size n:
//   1. Find largest among: i (parent), 2i+1 (left child), 2i+2 (right child)
//   2. If largest ≠ i: swap, then recurse on the swapped subtree.
// ─────────────────────────────────────────────────────────────────────────────
    void PageSorter::heapify(std::vector<PageRecord>& arr, int n, int i) {
        int largest = i;          // assume root is largest
        int left    = 2 * i + 1;  // left child index
        int right   = 2 * i + 2;  // right child index

        // Is left child larger than current largest?
        if (left < n && arr[left].accessFreq > arr[largest].accessFreq)
            largest = left;

        // Is right child larger than current largest?
        if (right < n && arr[right].accessFreq > arr[largest].accessFreq)
            largest = right;

        // If root is not the largest, swap and continue sifting down
        if (largest != i) {
            std::swap(arr[i], arr[largest]);
            heapify(arr, n, largest);  // Recursively heapify the affected subtree
        }
    }

// ─────────────────────────────────────────────────────────────────────────────
// buildMaxHeap – Floyd's linear heap construction. O(n).
//
// ALGORITHM:
//   Start from the last non-leaf node (n/2 - 1) and heapify downward.
//   This ensures the entire array satisfies max-heap property.
// ─────────────────────────────────────────────────────────────────────────────
    void PageSorter::buildMaxHeap(std::vector<PageRecord>& arr) {
        int n = static_cast<int>(arr.size());

        if (verbose_) {
            printSubHeader("Phase 1: Building Max Heap");
            std::cout << Color::YELLOW
                      << "  Starting from last non-leaf node (index " << n/2-1 << ")\n"
                      << Color::RESET;
        }

        // Start from last non-leaf and heapify every node upward
        for (int i = n / 2 - 1; i >= 0; --i) {
            heapify(arr, n, i);
            if (verbose_) {
                printHeapState(arr, n, i);
            }
        }

        if (verbose_) {
            std::cout << Color::BOLD_GREEN
                      << "  Max Heap built successfully!\n"
                      << Color::RESET;
        }
    }

// ─────────────────────────────────────────────────────────────────────────────
// heapSort – Main sort function. O(n log n) time, O(1) space.
//
// ALGORITHM:
//   Phase 1: Build max heap from unsorted array. O(n).
//   Phase 2: Repeatedly extract the max (root), place at end, reduce heap. O(n log n).
//   Result: Array sorted in ascending order (least-used pages first).
// ─────────────────────────────────────────────────────────────────────────────
    void PageSorter::heapSort() {
        if (pages_.empty()) {
            printWarning("No pages to sort.");
            return;
        }

        printSubHeader("HEAP SORT – By Access Frequency (Ascending)");
        int n = static_cast<int>(pages_.size());

        if (verbose_) {
            std::cout << Color::CYAN << "  Initial Array:\n" << Color::RESET;
            printHeapState(pages_, n, -1);
        }

        // Phase 1: Build max heap
        buildMaxHeap(pages_);

        if (verbose_) {
            std::cout << "\n" << Color::BOLD_CYAN
                      << "  After buildMaxHeap:\n" << Color::RESET;
            printHeapState(pages_, n, -1);
            printSubHeader("Phase 2: Extract Max – Place at End");
        }

        // Phase 2: Extract elements one by one
        for (int i = n - 1; i > 0; --i) {
            // Move current max (root) to end
            std::swap(pages_[0], pages_[i]);

            if (verbose_) {
                std::cout << Color::YELLOW
                          << "  Extracted max (freq=" << pages_[i].accessFreq
                          << " Block=" << pages_[i].blockId
                          << ") → placed at index " << i << "\n"
                          << Color::RESET;
                printHeapState(pages_, i, -1);
            }

            // Heapify the reduced heap (size = i)
            heapify(pages_, i, 0);
        }

        printSuccess("Heap sort complete. " + std::to_string(n) +
                     " pages sorted by frequency (ascending).");
        if (verbose_) {
            std::cout << Color::BOLD_GREEN << "  Sorted Array:\n" << Color::RESET;
            printHeapState(pages_, n, -1);
        }
    }

// ─────────────────────────────────────────────────────────────────────────────
// heapSortDescending – Sort hottest pages first.
// ─────────────────────────────────────────────────────────────────────────────
    void PageSorter::heapSortDescending() {
        heapSort();
        std::reverse(pages_.begin(), pages_.end());
    }

// ─────────────────────────────────────────────────────────────────────────────
// getTopKEvictionCandidates – Return K least-used pages. O(K log n).
// Uses a min-heap (std::priority_queue with greater<>) for efficiency.
// ─────────────────────────────────────────────────────────────────────────────
    std::vector<PageRecord> PageSorter::getTopKEvictionCandidates(int k) {
        if (pages_.empty()) return {};
        k = std::min(k, static_cast<int>(pages_.size()));

        // Min-heap: smallest frequency stays at top
        using PairType = std::pair<int, int>; // (freq, index)
        std::priority_queue<PairType, std::vector<PairType>,
                            std::greater<PairType>> minHeap;

        for (int i = 0; i < static_cast<int>(pages_.size()); ++i) {
            minHeap.push({pages_[i].accessFreq, i});
        }

        std::vector<PageRecord> candidates;
        for (int i = 0; i < k; ++i) {
            candidates.push_back(pages_[minHeap.top().second]);
            minHeap.pop();
        }
        return candidates;
    }

// ─────────────────────────────────────────────────────────────────────────────
// getTopKHotPages – Return K most-used pages. O(K log n).
// ─────────────────────────────────────────────────────────────────────────────
    std::vector<PageRecord> PageSorter::getTopKHotPages(int k) {
        if (pages_.empty()) return {};
        k = std::min(k, static_cast<int>(pages_.size()));

        using PairType = std::pair<int, int>;
        std::priority_queue<PairType> maxHeap;  // max-heap by default

        for (int i = 0; i < static_cast<int>(pages_.size()); ++i) {
            maxHeap.push({pages_[i].accessFreq, i});
        }

        std::vector<PageRecord> hot;
        for (int i = 0; i < k; ++i) {
            hot.push_back(pages_[maxHeap.top().second]);
            maxHeap.pop();
        }
        return hot;
    }

// ─────────────────────────────────────────────────────────────────────────────
// Load Data
// ─────────────────────────────────────────────────────────────────────────────
    void PageSorter::loadFromDirectory(const DistributionDirectory& dir) {
        pages_.clear();
        for (const auto& blk : dir.getAllBlocks()) {
            pages_.emplace_back(blk.blockId, blk.accessFreq,
                                blk.ownerId, blk.state, blk.version);
        }
        printSuccess("Loaded " + std::to_string(pages_.size()) +
                     " pages from distribution directory.");
    }

    void PageSorter::addPage(int blockId, int accessFreq, const std::string& ownerId,
                              PageState state, int version) {
        pages_.emplace_back(blockId, accessFreq, ownerId, state, version);
    }

// ─────────────────────────────────────────────────────────────────────────────
// Display
// ─────────────────────────────────────────────────────────────────────────────
    void PageSorter::printHeapState(const std::vector<PageRecord>& arr,
                                     int heapSize, int step) const {
        if (step >= 0)
            std::cout << "  [Step " << step << "] Heap: ";
        else
            std::cout << "  Array: ";

        std::cout << "[ ";
        for (int i = 0; i < static_cast<int>(arr.size()); ++i) {
            if (i < heapSize)
                std::cout << Color::GREEN << arr[i].accessFreq << Color::RESET;
            else
                std::cout << Color::RED << arr[i].accessFreq << Color::RESET;
            if (i < static_cast<int>(arr.size()) - 1) std::cout << ", ";
        }
        std::cout << " ]\n";
    }

    void PageSorter::display() const {
        printHeader("PAGE SORTER  [Heap Sort]");
        if (pages_.empty()) { printInfo("No pages loaded."); return; }

        std::cout << Color::BOLD_CYAN
                  << std::left
                  << std::setw(8)  << "BlockID"
                  << std::setw(10) << "Frequency"
                  << std::setw(14) << "Owner"
                  << std::setw(12) << "State"
                  << "Version\n"
                  << Color::RESET;
        printSeparator('-', 55);

        for (const auto& p : pages_) {
            std::cout << std::left
                      << std::setw(8)  << p.blockId
                      << std::setw(10) << p.accessFreq
                      << std::setw(14) << p.ownerId
                      << std::setw(12) << pageStateToString(p.state)
                      << p.version << "\n";
        }
    }

    void PageSorter::displayRanking() const {
        printHeader("PAGE FREQUENCY RANKING  [Heap Sort Result]");
        if (pages_.empty()) { printInfo("No pages. Run heapSort first."); return; }

        std::cout << Color::BOLD_CYAN
                  << std::setw(6)  << "Rank"
                  << std::setw(8)  << "BlockID"
                  << std::setw(12) << "Frequency"
                  << std::setw(14) << "Owner"
                  << "Eviction Priority\n"
                  << Color::RESET;
        printSeparator('-', 55);

        for (int i = 0; i < static_cast<int>(pages_.size()); ++i) {
            std::string priority =
                (i < 3)   ? Color::RED    + "HIGH"   + Color::RESET :
                (i < 7)   ? Color::YELLOW + "MEDIUM" + Color::RESET :
                             Color::GREEN  + "LOW"    + Color::RESET;

            std::cout << std::left
                      << std::setw(6)  << (i + 1)
                      << std::setw(8)  << pages_[i].blockId
                      << std::setw(12) << pages_[i].accessFreq
                      << std::setw(14) << pages_[i].ownerId
                      << priority << "\n";
        }
    }

// ─────────────────────────────────────────────────────────────────────────────
// Persistence
// ─────────────────────────────────────────────────────────────────────────────
    bool PageSorter::saveToFile(const std::string& filename) const {
        std::ofstream f(filename);
        if (!f.is_open()) { printError("Cannot open: " + filename); return false; }
        for (const auto& p : pages_) {
            f << p.blockId << "|" << p.accessFreq << "|"
              << p.ownerId << "|" << static_cast<int>(p.state) << "|"
              << p.version << "\n";
        }
        f.close();
        printSuccess("Pages saved to " + filename);
        return true;
    }

    bool PageSorter::loadFromFile(const std::string& filename) {
        std::ifstream f(filename);
        if (!f.is_open()) { printError("Cannot open: " + filename); return false; }
        pages_.clear();
        std::string line;
        while (std::getline(f, line)) {
            if (line.empty()) continue;
            std::istringstream ss(line);
            std::string tok;
            PageRecord p;
            std::getline(ss, tok, '|'); p.blockId    = std::stoi(tok);
            std::getline(ss, tok, '|'); p.accessFreq = std::stoi(tok);
            std::getline(ss, tok, '|'); p.ownerId    = tok;
            std::getline(ss, tok, '|'); p.state      = static_cast<PageState>(std::stoi(tok));
            std::getline(ss, tok, '|'); p.version    = std::stoi(tok);
            pages_.push_back(p);
        }
        f.close();
        printSuccess("Pages loaded from " + filename);
        return true;
    }

} // namespace CacheSync
