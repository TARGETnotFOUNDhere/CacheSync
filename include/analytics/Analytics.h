/*
 * =============================================================================
 * FILE        : Analytics.h
 * MODULE      : Analytics Dashboard
 * PURPOSE     : Aggregate and display system-wide statistics across all
 *               CacheSync modules in a single dashboard view.
 * =============================================================================
 */

#pragma once
#ifndef ANALYTICS_H
#define ANALYTICS_H

#include "../common/types.h"
#include "../common/utils.h"
#include "../directory/DistributionDirectory.h"
#include "../registry/MachineRegistry.h"
#include "../log/HistoryLog.h"
#include "../pipeline/AccessPipeline.h"
#include "../sorter/PageSorter.h"
#include "../cluster/ClusterGraph.h"
#include "../alignment/AlignmentController.h"
#include <string>
#include <iostream>

namespace CacheSync {

    class Analytics {
    private:
        const DistributionDirectory& dir_;
        const MachineRegistry&       registry_;
        const HistoryLog&            log_;
        const AccessPipeline&        pipeline_;
        const ClusterGraph&          graph_;
        const AlignmentController&   alignment_;

    public:
        Analytics(const DistributionDirectory& dir,
                  const MachineRegistry& registry,
                  const HistoryLog& log,
                  const AccessPipeline& pipeline,
                  const ClusterGraph& graph,
                  const AlignmentController& alignment);

        void displayDashboard() const;
        void displayBarChart(const std::string& title,
                             const std::vector<std::pair<std::string, int>>& data) const;
    };

} // namespace CacheSync

#endif // ANALYTICS_H
