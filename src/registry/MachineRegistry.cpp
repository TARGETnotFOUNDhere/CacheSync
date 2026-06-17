/*
 * =============================================================================
 * FILE        : MachineRegistry.cpp
 * MODULE      : Machine Serial Registry
 * DSA         : Hash Table (std::unordered_map<string, MachineInfo>)
 * =============================================================================
 */

#include "../../include/registry/MachineRegistry.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>

namespace CacheSync {

    MachineRegistry::MachineRegistry() : nextNodeIndex_(0) {
        registry_.reserve(64);
    }

// ─────────────────────────────────────────────────────────────────────────────
// registerMachine – O(1) average
// ─────────────────────────────────────────────────────────────────────────────
    bool MachineRegistry::registerMachine(const std::string& serialId,
                                           const std::string& hostname,
                                           const std::string& ip,
                                           int cpuCores, int memGB) {
        if (!isValidId(serialId)) {
            printError("Invalid serial ID.");
            return false;
        }
        if (registry_.count(serialId)) {
            printWarning("Machine " + serialId + " already registered.");
            return false;
        }
        if (cpuCores <= 0 || memGB <= 0) {
            printError("CPU cores and memory must be positive.");
            return false;
        }

        MachineInfo info(serialId, hostname, ip, cpuCores, memGB, nextNodeIndex_++);
        registry_[serialId] = info;
        printSuccess("Machine registered: " + serialId +
                     " | Host: " + hostname +
                     " | IP: " + ip +
                     " | Node#: " + std::to_string(info.nodeIndex));
        return true;
    }

// ─────────────────────────────────────────────────────────────────────────────
// deregisterMachine – O(1) average
// ─────────────────────────────────────────────────────────────────────────────
    bool MachineRegistry::deregisterMachine(const std::string& serialId) {
        auto it = registry_.find(serialId);
        if (it == registry_.end()) {
            printError("Machine " + serialId + " not found.");
            return false;
        }
        registry_.erase(it);
        printSuccess("Machine " + serialId + " deregistered.");
        return true;
    }

// ─────────────────────────────────────────────────────────────────────────────
// getMachine – O(1) average
// ─────────────────────────────────────────────────────────────────────────────
    MachineInfo* MachineRegistry::getMachine(const std::string& serialId) {
        auto it = registry_.find(serialId);
        if (it == registry_.end()) return nullptr;
        return &(it->second);
    }

// ─────────────────────────────────────────────────────────────────────────────
// updateStatus – O(1) average
// ─────────────────────────────────────────────────────────────────────────────
    bool MachineRegistry::updateStatus(const std::string& serialId, MachineStatus status) {
        auto it = registry_.find(serialId);
        if (it == registry_.end()) {
            printError("Machine " + serialId + " not found.");
            return false;
        }
        it->second.status = status;
        printSuccess(serialId + " status → " + machineStatusToString(status));
        return true;
    }

    bool MachineRegistry::incrementRequestCount(const std::string& serialId) {
        auto it = registry_.find(serialId);
        if (it == registry_.end()) return false;
        ++it->second.requestsHandled;
        return true;
    }

    bool MachineRegistry::incrementCachedBlocks(const std::string& serialId, int delta) {
        auto it = registry_.find(serialId);
        if (it == registry_.end()) return false;
        it->second.cachedBlocks = std::max(0, it->second.cachedBlocks + delta);
        return true;
    }

// ─────────────────────────────────────────────────────────────────────────────
// Queries
// ─────────────────────────────────────────────────────────────────────────────
    bool MachineRegistry::exists(const std::string& serialId) const {
        return registry_.count(serialId) > 0;
    }

    int MachineRegistry::getSize() const { return static_cast<int>(registry_.size()); }

    int MachineRegistry::getNodeIndex(const std::string& serialId) const {
        auto it = registry_.find(serialId);
        if (it == registry_.end()) return -1;
        return it->second.nodeIndex;
    }

    std::string MachineRegistry::getSerialByIndex(int index) const {
        for (const auto& [id, info] : registry_) {
            if (info.nodeIndex == index) return id;
        }
        return "";
    }

    std::vector<std::string> MachineRegistry::getAllSerialIds() const {
        std::vector<std::string> ids;
        ids.reserve(registry_.size());
        for (const auto& [id, _] : registry_) ids.push_back(id);
        return ids;
    }

    std::vector<MachineInfo> MachineRegistry::getAllMachines() const {
        std::vector<MachineInfo> result;
        result.reserve(registry_.size());
        for (const auto& [_, info] : registry_) result.push_back(info);
        return result;
    }

    int MachineRegistry::getOnlineCount() const {
        int cnt = 0;
        for (const auto& [_, info] : registry_)
            if (info.status == MachineStatus::ONLINE) ++cnt;
        return cnt;
    }

// ─────────────────────────────────────────────────────────────────────────────
// display – O(M)
// ─────────────────────────────────────────────────────────────────────────────
    void MachineRegistry::display() const {
        printHeader("MACHINE SERIAL REGISTRY  [Hash Table]");
        if (registry_.empty()) {
            printInfo("No machines registered.");
            return;
        }
        std::cout << Color::BOLD_CYAN
                  << std::left
                  << std::setw(14) << "SerialID"
                  << std::setw(14) << "Hostname"
                  << std::setw(16) << "IP Address"
                  << std::setw(12) << "Status"
                  << std::setw(6)  << "CPU"
                  << std::setw(6)  << "Mem"
                  << std::setw(8)  << "Node#"
                  << std::setw(8)  << "Blocks"
                  << "Requests\n"
                  << Color::RESET;
        printSeparator('-', 90);

        std::vector<const MachineInfo*> sorted;
        for (const auto& [_, info] : registry_) sorted.push_back(&info);
        std::sort(sorted.begin(), sorted.end(),
                  [](const MachineInfo* a, const MachineInfo* b){
                      return a->nodeIndex < b->nodeIndex; });

        for (const auto* m : sorted) {
            std::string statusColor =
                (m->status == MachineStatus::ONLINE)  ? Color::GREEN  :
                (m->status == MachineStatus::BUSY)    ? Color::YELLOW :
                (m->status == MachineStatus::OFFLINE) ? Color::RED    :
                                                         Color::WHITE;
            std::cout << std::left
                      << std::setw(14) << m->serialId
                      << std::setw(14) << m->hostname
                      << std::setw(16) << m->ipAddress
                      << statusColor
                      << std::setw(12) << machineStatusToString(m->status)
                      << Color::RESET
                      << std::setw(6)  << m->cpuCores
                      << std::setw(6)  << (std::to_string(m->memoryGB) + "G")
                      << std::setw(8)  << m->nodeIndex
                      << std::setw(8)  << m->cachedBlocks
                      << m->requestsHandled << "\n";
        }
        printSeparator('-', 90);
        std::cout << Color::BOLD << "  Total: " << registry_.size()
                  << "  Online: " << getOnlineCount() << Color::RESET << "\n";
    }

    void MachineRegistry::displayMachine(const std::string& serialId) const {
        auto it = registry_.find(serialId);
        if (it == registry_.end()) {
            printError("Machine " + serialId + " not found.");
            return;
        }
        const MachineInfo& m = it->second;
        printSubHeader("Machine Details – " + serialId);
        std::cout << "  Serial ID     : " << m.serialId      << "\n"
                  << "  Hostname      : " << m.hostname       << "\n"
                  << "  IP Address    : " << m.ipAddress      << "\n"
                  << "  Status        : " << machineStatusToString(m.status) << "\n"
                  << "  CPU Cores     : " << m.cpuCores       << "\n"
                  << "  Memory        : " << m.memoryGB       << " GB\n"
                  << "  Node Index    : " << m.nodeIndex      << "\n"
                  << "  Cached Blocks : " << m.cachedBlocks   << "\n"
                  << "  Req Handled   : " << m.requestsHandled<< "\n"
                  << "  Registered At : " << m.registeredAt   << "\n";
    }

// ─────────────────────────────────────────────────────────────────────────────
// Persistence
// ─────────────────────────────────────────────────────────────────────────────
    bool MachineRegistry::saveToFile(const std::string& filename) const {
        std::ofstream f(filename);
        if (!f.is_open()) { printError("Cannot open: " + filename); return false; }
        for (const auto& [_, m] : registry_) {
            f << m.serialId << "|" << m.hostname << "|" << m.ipAddress << "|"
              << static_cast<int>(m.status) << "|" << m.cpuCores << "|"
              << m.memoryGB << "|" << m.cachedBlocks << "|"
              << m.requestsHandled << "|" << m.nodeIndex << "\n";
        }
        f.close();
        printSuccess("Registry saved to " + filename);
        return true;
    }

    bool MachineRegistry::loadFromFile(const std::string& filename) {
        std::ifstream f(filename);
        if (!f.is_open()) { printError("Cannot open: " + filename); return false; }
        registry_.clear();
        nextNodeIndex_ = 0;
        std::string line;
        while (std::getline(f, line)) {
            if (line.empty()) continue;
            std::istringstream ss(line);
            std::string tok;
            MachineInfo m;
            std::getline(ss, tok, '|'); m.serialId         = tok;
            std::getline(ss, tok, '|'); m.hostname         = tok;
            std::getline(ss, tok, '|'); m.ipAddress        = tok;
            std::getline(ss, tok, '|'); m.status           = static_cast<MachineStatus>(std::stoi(tok));
            std::getline(ss, tok, '|'); m.cpuCores         = std::stoi(tok);
            std::getline(ss, tok, '|'); m.memoryGB         = std::stoi(tok);
            std::getline(ss, tok, '|'); m.cachedBlocks     = std::stoi(tok);
            std::getline(ss, tok, '|'); m.requestsHandled  = std::stoi(tok);
            std::getline(ss, tok, '|'); m.nodeIndex        = std::stoi(tok);
            registry_[m.serialId] = m;
            if (m.nodeIndex >= nextNodeIndex_) nextNodeIndex_ = m.nodeIndex + 1;
        }
        f.close();
        printSuccess("Registry loaded from " + filename);
        return true;
    }

} // namespace CacheSync
