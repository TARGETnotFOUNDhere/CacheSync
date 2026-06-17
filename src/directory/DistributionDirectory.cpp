/*
 * =============================================================================
 * FILE        : DistributionDirectory.cpp
 * MODULE      : Distribution Directory
 * DSA         : Hash Table (std::unordered_map<int, CacheBlock>)
 * =============================================================================
 */

#include "../../include/directory/DistributionDirectory.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <iomanip>

namespace CacheSync {

// ─────────────────────────────────────────────────────────────────────────────
// Constructor
// ─────────────────────────────────────────────────────────────────────────────
    DistributionDirectory::DistributionDirectory()
        : totalBlocks_(0), totalAccessCount_(0) {
        // Reserve initial bucket count → reduces rehashing, improves O(1) guarantee
        directory_.reserve(128);
    }

// ─────────────────────────────────────────────────────────────────────────────
// addBlock – O(1) average
// ─────────────────────────────────────────────────────────────────────────────
    bool DistributionDirectory::addBlock(int blockId, const std::string& ownerId,
                                          int blockSize) {
        if (blockId < 0) {
            printError("Invalid block ID: must be non-negative.");
            return false;
        }
        if (!isValidId(ownerId)) {
            printError("Invalid owner ID.");
            return false;
        }
        if (directory_.count(blockId)) {
            printWarning("Block " + std::to_string(blockId) + " already exists.");
            return false;
        }

        CacheBlock block(blockId, ownerId, blockSize);
        directory_[blockId] = block;
        ++totalBlocks_;
        printSuccess("Block " + std::to_string(blockId) +
                     " added. Owner: " + ownerId +
                     " | State: EXCLUSIVE | Version: 1");
        return true;
    }

// ─────────────────────────────────────────────────────────────────────────────
// removeBlock – O(1) average
// ─────────────────────────────────────────────────────────────────────────────
    bool DistributionDirectory::removeBlock(int blockId) {
        auto it = directory_.find(blockId);
        if (it == directory_.end()) {
            printError("Block " + std::to_string(blockId) + " not found.");
            return false;
        }
        directory_.erase(it);
        --totalBlocks_;
        printSuccess("Block " + std::to_string(blockId) + " removed from directory.");
        return true;
    }

// ─────────────────────────────────────────────────────────────────────────────
// lookupBlock – O(1) average
// ─────────────────────────────────────────────────────────────────────────────
    CacheBlock* DistributionDirectory::lookupBlock(int blockId) {
        auto it = directory_.find(blockId);
        if (it == directory_.end()) return nullptr;
        return &(it->second);
    }

// ─────────────────────────────────────────────────────────────────────────────
// updateBlockState – O(1) average
// ─────────────────────────────────────────────────────────────────────────────
    bool DistributionDirectory::updateBlockState(int blockId, PageState newState,
                                                  const std::string& newOwner) {
        auto it = directory_.find(blockId);
        if (it == directory_.end()) {
            printError("Block " + std::to_string(blockId) + " not found.");
            return false;
        }
        it->second.state = newState;
        if (!newOwner.empty()) {
            it->second.ownerId = newOwner;
        }
        if (newState == PageState::MODIFIED) {
            ++it->second.version;
        }
        it->second.lastAccessed = getCurrentTimestamp();
        return true;
    }

// ─────────────────────────────────────────────────────────────────────────────
// addSharer – O(1) average
// ─────────────────────────────────────────────────────────────────────────────
    bool DistributionDirectory::addSharer(int blockId, const std::string& machineId) {
        auto it = directory_.find(blockId);
        if (it == directory_.end()) return false;
        it->second.sharers.insert(machineId);
        it->second.state = PageState::SHARED;
        return true;
    }

// ─────────────────────────────────────────────────────────────────────────────
// removeSharer – O(1) average
// ─────────────────────────────────────────────────────────────────────────────
    bool DistributionDirectory::removeSharer(int blockId, const std::string& machineId) {
        auto it = directory_.find(blockId);
        if (it == directory_.end()) return false;
        it->second.sharers.erase(machineId);
        if (it->second.sharers.empty()) {
            it->second.state = PageState::INVALID;
        }
        return true;
    }

// ─────────────────────────────────────────────────────────────────────────────
// invalidateBlock – O(S) where S = sharer count
// ─────────────────────────────────────────────────────────────────────────────
    bool DistributionDirectory::invalidateBlock(int blockId) {
        auto it = directory_.find(blockId);
        if (it == directory_.end()) {
            printError("Block " + std::to_string(blockId) + " not found for invalidation.");
            return false;
        }
        it->second.sharers.clear();
        it->second.state   = PageState::INVALID;
        it->second.ownerId = "";
        printSuccess("Block " + std::to_string(blockId) + " invalidated in all caches.");
        return true;
    }

// ─────────────────────────────────────────────────────────────────────────────
// incrementAccess – O(1) average
// ─────────────────────────────────────────────────────────────────────────────
    bool DistributionDirectory::incrementAccess(int blockId) {
        auto it = directory_.find(blockId);
        if (it == directory_.end()) return false;
        ++it->second.accessFreq;
        ++totalAccessCount_;
        it->second.lastAccessed = getCurrentTimestamp();
        return true;
    }

// ─────────────────────────────────────────────────────────────────────────────
// Queries
// ─────────────────────────────────────────────────────────────────────────────
    bool DistributionDirectory::exists(int blockId) const {
        return directory_.count(blockId) > 0;
    }

    int DistributionDirectory::getSize() const { return totalBlocks_; }

    int DistributionDirectory::getTotalAccesses() const { return totalAccessCount_; }

    std::string DistributionDirectory::getMostActiveBlock() const {
        if (directory_.empty()) return "N/A";
        int maxFreq = -1;
        int hotBlock = -1;
        for (const auto& [id, blk] : directory_) {
            if (blk.accessFreq > maxFreq) {
                maxFreq  = blk.accessFreq;
                hotBlock = id;
            }
        }
        return "Block-" + std::to_string(hotBlock) +
               " (freq=" + std::to_string(maxFreq) + ")";
    }

    std::vector<CacheBlock> DistributionDirectory::getAllBlocks() const {
        std::vector<CacheBlock> result;
        result.reserve(directory_.size());
        for (const auto& [id, blk] : directory_) result.push_back(blk);
        return result;
    }

    std::vector<std::string> DistributionDirectory::getSharers(int blockId) const {
        auto it = directory_.find(blockId);
        if (it == directory_.end()) return {};
        return { it->second.sharers.begin(), it->second.sharers.end() };
    }

// ─────────────────────────────────────────────────────────────────────────────
// display – O(P)
// ─────────────────────────────────────────────────────────────────────────────
    void DistributionDirectory::display() const {
        printHeader("DISTRIBUTION DIRECTORY  [Hash Table]");
        if (directory_.empty()) {
            printInfo("Directory is empty.");
            return;
        }
        std::cout << Color::BOLD_CYAN
                  << std::left
                  << std::setw(8)  << "BlkID"
                  << std::setw(14) << "Owner"
                  << std::setw(12) << "State"
                  << std::setw(8)  << "Ver"
                  << std::setw(8)  << "Freq"
                  << std::setw(10) << "Sharers"
                  << "Last Access\n"
                  << Color::RESET;
        printSeparator('-', 80);

        // Collect and sort by blockId for consistent display
        std::vector<const CacheBlock*> sorted;
        for (const auto& [id, blk] : directory_) sorted.push_back(&blk);
        std::sort(sorted.begin(), sorted.end(),
                  [](const CacheBlock* a, const CacheBlock* b){ return a->blockId < b->blockId; });

        for (const auto* blk : sorted) {
            std::string stateStr = pageStateToString(blk->state);
            std::string stateColor =
                (blk->state == PageState::MODIFIED)  ? Color::RED    :
                (blk->state == PageState::EXCLUSIVE) ? Color::GREEN  :
                (blk->state == PageState::SHARED)    ? Color::YELLOW :
                                                        Color::WHITE;

            std::cout << std::left
                      << std::setw(8)  << blk->blockId
                      << std::setw(14) << blk->ownerId
                      << stateColor << std::setw(12) << stateStr << Color::RESET
                      << std::setw(8)  << blk->version
                      << std::setw(8)  << blk->accessFreq
                      << std::setw(10) << blk->sharers.size()
                      << blk->lastAccessed << "\n";
        }
        printSeparator('-', 80);
        std::cout << Color::BOLD << "  Total Blocks: " << totalBlocks_
                  << "  |  Total Accesses: " << totalAccessCount_ << Color::RESET << "\n";
    }

    void DistributionDirectory::displayBlock(int blockId) const {
        auto it = directory_.find(blockId);
        if (it == directory_.end()) {
            printError("Block " + std::to_string(blockId) + " not found.");
            return;
        }
        const CacheBlock& blk = it->second;
        printSubHeader("Block Details – ID: " + std::to_string(blockId));
        std::cout << "  Block ID     : " << blk.blockId    << "\n"
                  << "  Owner        : " << blk.ownerId    << "\n"
                  << "  State        : " << pageStateToString(blk.state) << "\n"
                  << "  Version      : " << blk.version    << "\n"
                  << "  Access Freq  : " << blk.accessFreq << "\n"
                  << "  Block Size   : " << blk.size       << " bytes\n"
                  << "  Last Accessed: " << blk.lastAccessed << "\n"
                  << "  Sharers      : ";
        for (const auto& s : blk.sharers) std::cout << s << " ";
        std::cout << "\n";
    }

    void DistributionDirectory::displayStats() const {
        printSubHeader("Directory Statistics");
        std::cout << "  Total Blocks      : " << totalBlocks_      << "\n"
                  << "  Total Accesses    : " << totalAccessCount_ << "\n"
                  << "  Most Active Block : " << getMostActiveBlock() << "\n";
    }

// ─────────────────────────────────────────────────────────────────────────────
// Persistence
// ─────────────────────────────────────────────────────────────────────────────
    bool DistributionDirectory::saveToFile(const std::string& filename) const {
        std::ofstream f(filename);
        if (!f.is_open()) { printError("Cannot open: " + filename); return false; }
        for (const auto& [id, blk] : directory_) {
            f << blk.blockId << "|" << blk.ownerId << "|"
              << static_cast<int>(blk.state) << "|" << blk.version << "|"
              << blk.accessFreq << "|" << blk.size << "\n";
        }
        f.close();
        printSuccess("Directory saved to " + filename);
        return true;
    }

    bool DistributionDirectory::loadFromFile(const std::string& filename) {
        std::ifstream f(filename);
        if (!f.is_open()) { printError("Cannot open: " + filename); return false; }
        directory_.clear();
        totalBlocks_ = 0;
        std::string line;
        while (std::getline(f, line)) {
            if (line.empty()) continue;
            std::istringstream ss(line);
            std::string token;
            CacheBlock blk;
            std::getline(ss, token, '|'); blk.blockId    = std::stoi(token);
            std::getline(ss, token, '|'); blk.ownerId    = token;
            std::getline(ss, token, '|'); blk.state      = static_cast<PageState>(std::stoi(token));
            std::getline(ss, token, '|'); blk.version    = std::stoi(token);
            std::getline(ss, token, '|'); blk.accessFreq = std::stoi(token);
            std::getline(ss, token, '|'); blk.size       = std::stoi(token);
            directory_[blk.blockId] = blk;
            ++totalBlocks_;
            totalAccessCount_ += blk.accessFreq;
        }
        f.close();
        printSuccess("Directory loaded from " + filename +
                     " (" + std::to_string(totalBlocks_) + " blocks)");
        return true;
    }

} // namespace CacheSync
