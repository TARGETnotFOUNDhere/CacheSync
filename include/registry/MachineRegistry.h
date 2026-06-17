/*
 * =============================================================================
 * FILE        : MachineRegistry.h
 * MODULE      : Machine Serial Registry
 * DSA USED    : Hash Table (std::unordered_map<string, MachineInfo>)
 * PURPOSE     : Instant hardware identification and metadata management
 *               for all nodes in the distributed cluster.
 *
 * WHY HASH TABLE:
 *   - Machine serial IDs are strings → hashed to O(1) bucket access.
 *   - Registration, lookup, and status updates are the hottest operations.
 *   - Dynamic membership: machines join/leave the cluster at runtime.
 *
 * COMPLEXITY:
 *   - registerMachine()  → O(1) average
 *   - lookupMachine()    → O(1) average
 *   - updateStatus()     → O(1) average
 *   - display()          → O(M)
 * =============================================================================
 */

#pragma once
#ifndef MACHINE_REGISTRY_H
#define MACHINE_REGISTRY_H

#include "../common/types.h"
#include "../common/utils.h"
#include <unordered_map>
#include <vector>
#include <string>
#include <iostream>

namespace CacheSync {

// ─────────────────────────────────────────────────────────────────────────────
// DATA MODEL: MachineInfo
// ─────────────────────────────────────────────────────────────────────────────
    struct MachineInfo {
        std::string   serialId;        // Unique hardware serial (key)
        std::string   hostname;        // Human-readable hostname
        std::string   ipAddress;       // Network address
        MachineStatus status;          // ONLINE / OFFLINE / BUSY / MAINTENANCE
        int           cpuCores;        // Number of CPU cores
        int           memoryGB;        // RAM in gigabytes
        int           cachedBlocks;    // Number of blocks currently cached
        int           requestsHandled; // Total requests this machine has processed
        std::string   registeredAt;    // Timestamp of registration
        int           nodeIndex;       // Numeric index used for graph vertices

        MachineInfo()
            : status(MachineStatus::OFFLINE), cpuCores(1), memoryGB(1),
              cachedBlocks(0), requestsHandled(0), nodeIndex(-1) {
            registeredAt = getCurrentTimestamp();
        }

        MachineInfo(const std::string& id, const std::string& host,
                    const std::string& ip, int cores, int mem, int idx)
            : serialId(id), hostname(host), ipAddress(ip),
              status(MachineStatus::ONLINE), cpuCores(cores), memoryGB(mem),
              cachedBlocks(0), requestsHandled(0), nodeIndex(idx) {
            registeredAt = getCurrentTimestamp();
        }
    };

// ─────────────────────────────────────────────────────────────────────────────
// CLASS: MachineRegistry
// ─────────────────────────────────────────────────────────────────────────────
    class MachineRegistry {
    private:
        // KEY DSA: Hash Table — serial string → MachineInfo
        std::unordered_map<std::string, MachineInfo> registry_;
        int nextNodeIndex_;

    public:
        MachineRegistry();
        ~MachineRegistry() = default;

        // ── Core Operations ───────────────────────────────────────────────────
        bool  registerMachine(const std::string& serialId,
                              const std::string& hostname,
                              const std::string& ip,
                              int cpuCores, int memGB);

        bool  deregisterMachine(const std::string& serialId);

        /**
         * getMachine – Returns pointer to MachineInfo or nullptr.
         * Time: O(1) average
         */
        MachineInfo* getMachine(const std::string& serialId);

        bool  updateStatus(const std::string& serialId, MachineStatus status);
        bool  incrementRequestCount(const std::string& serialId);
        bool  incrementCachedBlocks(const std::string& serialId, int delta = 1);

        // ── Queries ───────────────────────────────────────────────────────────
        bool                     exists(const std::string& serialId) const;
        int                      getSize()       const;
        int                      getNodeIndex(const std::string& serialId) const;
        std::string              getSerialByIndex(int index) const;
        std::vector<std::string> getAllSerialIds() const;
        std::vector<MachineInfo> getAllMachines()  const;
        int                      getOnlineCount()  const;

        // ── Display ───────────────────────────────────────────────────────────
        void display()     const;
        void displayMachine(const std::string& serialId) const;

        // ── Persistence ───────────────────────────────────────────────────────
        bool saveToFile(const std::string& filename) const;
        bool loadFromFile(const std::string& filename);
    };

} // namespace CacheSync

#endif // MACHINE_REGISTRY_H
