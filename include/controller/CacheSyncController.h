/*
 * =============================================================================
 * FILE        : CacheSyncController.h
 * MODULE      : Central Orchestrator
 * PURPOSE     : Wires all 8 DSA modules together, implements the coherence
 *               protocol, and exposes the simulation interface.
 * =============================================================================
 */

#pragma once
#ifndef CACHESYNC_CONTROLLER_H
#define CACHESYNC_CONTROLLER_H

#include "../directory/DistributionDirectory.h"
#include "../registry/MachineRegistry.h"
#include "../log/HistoryLog.h"
#include "../pipeline/AccessPipeline.h"
#include "../sorter/PageSorter.h"
#include "../cluster/ClusterGraph.h"
#include "../coherence/CoherenceChannel.h"
#include "../alignment/AlignmentController.h"
#include "../analytics/Analytics.h"
#include <string>
#include <memory>

namespace CacheSync {

    class CacheSyncController {
    private:
        DistributionDirectory  directory_;
        MachineRegistry        registry_;
        HistoryLog             log_;
        AccessPipeline         pipeline_;
        PageSorter             sorter_;
        ClusterGraph           graph_;
        CoherenceChannel*      channel_;     // Raw ptr — initialized after graph_
        AlignmentController    alignment_;
        Analytics*             analytics_;

        // ── Protocol Helpers ──────────────────────────────────────────────────
        void handleReadProtocol(const AccessRequest& req);
        void handleWriteProtocol(const AccessRequest& req);
        void handleInvalidateProtocol(const AccessRequest& req);
        void handleEvictProtocol(const AccessRequest& req);

    public:
        CacheSyncController();
        ~CacheSyncController();

        // Disable copy/move to prevent dangling channel pointer
        CacheSyncController(const CacheSyncController&) = delete;
        CacheSyncController& operator=(const CacheSyncController&) = delete;

        // ── Setup ─────────────────────────────────────────────────────────────
        void loadSampleData();

        // ── Core Operations ───────────────────────────────────────────────────
        bool processNextRequest();
        void processAllRequests();
        void runSimulation(int steps = 10);

        // ── Module Access ─────────────────────────────────────────────────────
        DistributionDirectory& getDirectory()    { return directory_; }
        MachineRegistry&       getRegistry()     { return registry_; }
        HistoryLog&            getLog()          { return log_; }
        AccessPipeline&        getPipeline()     { return pipeline_; }
        PageSorter&            getSorter()       { return sorter_; }
        ClusterGraph&          getGraph()        { return graph_; }
        CoherenceChannel*      getChannel()      { return channel_; }
        AlignmentController&   getAlignment()    { return alignment_; }

        // ── Persistence ───────────────────────────────────────────────────────
        void saveAll(const std::string& dataDir) const;
        void loadAll(const std::string& dataDir);

        // ── Search ────────────────────────────────────────────────────────────
        void globalSearch(const std::string& query) const;

        // ── Display ───────────────────────────────────────────────────────────
        void displayAnalytics();
    };

} // namespace CacheSync

#endif // CACHESYNC_CONTROLLER_H
