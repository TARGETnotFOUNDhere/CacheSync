/*
 * =============================================================================
 * FILE        : Analytics.cpp
 * MODULE      : Analytics Dashboard
 * =============================================================================
 */

#include "../../include/analytics/Analytics.h"
#include <iomanip>
#include <algorithm>

namespace CacheSync {

    Analytics::Analytics(const DistributionDirectory& dir,
                          const MachineRegistry& registry,
                          const HistoryLog& log,
                          const AccessPipeline& pipeline,
                          const ClusterGraph& graph,
                          const AlignmentController& alignment)
        : dir_(dir), registry_(registry), log_(log),
          pipeline_(pipeline), graph_(graph), alignment_(alignment) {}

    void Analytics::displayDashboard() const {
        printHeader("CACHESYNC ANALYTICS DASHBOARD");

        // ── Row 1: Core Counts ────────────────────────────────────────────────
        std::cout << "\n";
        printSeparator('-', 60);
        std::cout << Color::BOLD_CYAN << "  SYSTEM OVERVIEW\n" << Color::RESET;
        printSeparator('-', 60);

        auto row = [](const std::string& label, const std::string& value,
                      const std::string& color = Color::BOLD_GREEN) {
            std::cout << "  " << std::left << std::setw(32) << label
                      << color << value << Color::RESET << "\n";
        };

        row("Total Cache Blocks",       std::to_string(dir_.getSize()));
        row("Total Cluster Nodes",      std::to_string(graph_.getNodeCount()));
        row("Total Network Edges",      std::to_string(graph_.getEdgeCount()));
        row("Registered Machines",      std::to_string(registry_.getSize()));
        row("Online Machines",          std::to_string(registry_.getOnlineCount()),  Color::GREEN);
        row("Pending Requests",         std::to_string(pipeline_.getSize()),
            pipeline_.getSize() > 0 ? Color::YELLOW : Color::GREEN);
        row("Requests Processed",       std::to_string(pipeline_.getTotalProcessed()));
        row("History Log Entries",      std::to_string(log_.getSize()));
        row("Storage Partitions",       std::to_string(alignment_.getPartitionCount()));
        row("Total Directory Accesses", std::to_string(dir_.getTotalAccesses()));
        row("Most Active Block",        dir_.getMostActiveBlock(), Color::BOLD_YELLOW);
        row("Total Space Partitioned",  std::to_string(alignment_.getTotalPartitionedSpace()) + " bytes");

        // ── Row 2: Health Indicators ──────────────────────────────────────────
        std::cout << "\n";
        printSeparator('-', 60);
        std::cout << Color::BOLD_CYAN << "  SYSTEM HEALTH\n" << Color::RESET;
        printSeparator('-', 60);

        double pipelineUtil = (pipeline_.getMaxCapacity() > 0)
            ? (100.0 * pipeline_.getSize() / pipeline_.getMaxCapacity()) : 0;
        double logUtil = (MAX_LOG_ENTRIES > 0)
            ? (100.0 * log_.getSize() / MAX_LOG_ENTRIES) : 0;

        auto healthBar = [](const std::string& label, double pct) {
            int filled = static_cast<int>(pct / 5);
            std::string bar = "  [";
            for (int i = 0; i < 20; ++i)
                bar += (i < filled) ? "█" : "░";
            bar += "] " + std::to_string(static_cast<int>(pct)) + "%";
            std::string color = (pct > 80) ? Color::RED :
                                (pct > 50) ? Color::YELLOW : Color::GREEN;
            std::cout << "  " << std::left << std::setw(26) << label
                      << color << bar << Color::RESET << "\n";
        };

        healthBar("Pipeline Utilization", pipelineUtil);
        healthBar("Log Utilization",      logUtil);

        std::cout << "\n";
        printSeparator('=', 60);
        std::cout << Color::BOLD_YELLOW
                  << "  CacheSync v" << VERSION << "  |  " << getCurrentTimestamp()
                  << Color::RESET << "\n";
        printSeparator('=', 60);
    }

    void Analytics::displayBarChart(
            const std::string& title,
            const std::vector<std::pair<std::string, int>>& data) const {
        if (data.empty()) return;
        printSubHeader(title);

        int maxVal = 0;
        for (const auto& [_, v] : data) maxVal = std::max(maxVal, v);
        if (maxVal == 0) maxVal = 1;

        for (const auto& [label, val] : data) {
            int barLen = static_cast<int>(40.0 * val / maxVal);
            std::cout << "  " << std::left << std::setw(14) << label << " | ";
            std::cout << Color::CYAN;
            for (int i = 0; i < barLen; ++i) std::cout << "█";
            std::cout << Color::RESET << " " << val << "\n";
        }
    }

} // namespace CacheSync
