/*
 * =============================================================================
 * FILE        : CoherenceChannel.cpp
 * MODULE      : Coherence Channel
 * DSA         : Dijkstra's Algorithm using std::priority_queue (min-heap)
 *
 * DIJKSTRA STEP-BY-STEP:
 *   priority_queue stores (distance, node) pairs.
 *   "greater<>" makes it a MIN-heap (smallest dist at top).
 *   Each node is relaxed when a shorter path is found.
 *   Parent array enables path reconstruction.
 * =============================================================================
 */

#include "../../include/coherence/CoherenceChannel.h"
#include <queue>
#include <limits>
#include <iomanip>
#include <stdexcept>

namespace CacheSync {

    CoherenceChannel::CoherenceChannel(const ClusterGraph& graph)
        : graph_(graph) {}

// ─────────────────────────────────────────────────────────────────────────────
// dijkstra – Core Algorithm. O((V + E) log V).
//
// Uses a MIN-HEAP (priority_queue with std::greater):
//   - Each entry: (current_distance, node_index)
//   - Extract the node with MINIMUM distance at each step (greedy)
//   - Relax all outgoing edges → if shorter path found, push to heap
// ─────────────────────────────────────────────────────────────────────────────
    void CoherenceChannel::dijkstra(int source,
                                     std::vector<int>& dist,
                                     std::vector<int>& parent) const {
        int V = graph_.getNodeCount();
        dist.assign(V, INF_LATENCY);
        parent.assign(V, -1);

        // Min-heap: (distance, node)
        using PairInt = std::pair<int, int>;
        std::priority_queue<PairInt,
                            std::vector<PairInt>,
                            std::greater<PairInt>> minHeap;

        dist[source] = 0;
        minHeap.push({0, source});    // Start from source with distance 0

        while (!minHeap.empty()) {
            auto [d, u] = minHeap.top();
            minHeap.pop();

            // If this entry is stale (already processed with shorter dist), skip
            if (d > dist[u]) continue;

            // Relax all edges from u
            for (const auto& edge : graph_.getNeighbors(u)) {
                int v   = edge.neighbor;
                int w   = edge.latency;

                // RELAXATION: can we reach v faster via u?
                if (dist[u] + w < dist[v]) {
                    dist[v]   = dist[u] + w;   // Update shortest distance
                    parent[v] = u;              // Record predecessor for path
                    minHeap.push({dist[v], v}); // Push updated distance to heap
                }
            }
        }
    }

// ─────────────────────────────────────────────────────────────────────────────
// reconstructPath – Walk parent[] array backward from dst to src. O(V).
// ─────────────────────────────────────────────────────────────────────────────
    std::vector<int> CoherenceChannel::reconstructPath(
            const std::vector<int>& parent, int src, int dst) const {
        std::vector<int> path;
        for (int v = dst; v != -1; v = parent[v]) {
            path.push_back(v);
            if (v == src) break;
        }
        std::reverse(path.begin(), path.end());
        // Validate: path must start at src
        if (path.empty() || path[0] != src) return {};
        return path;
    }

// ─────────────────────────────────────────────────────────────────────────────
// findShortestPath – Public API. O((V + E) log V).
// ─────────────────────────────────────────────────────────────────────────────
    PathResult CoherenceChannel::findShortestPath(int src, int dst) const {
        PathResult result;
        result.source      = src;
        result.destination = dst;

        if (!graph_.isValidNode(src) || !graph_.isValidNode(dst)) {
            printError("Invalid node(s): " + std::to_string(src) +
                       " or " + std::to_string(dst));
            return result;
        }

        if (src == dst) {
            result.totalLatency = 0;
            result.path         = {src};
            result.reachable    = true;
            return result;
        }

        std::vector<int> dist, parent;
        dijkstra(src, dist, parent);

        result.totalLatency = dist[dst];
        result.reachable    = (dist[dst] < INF_LATENCY);

        if (result.reachable) {
            result.path = reconstructPath(parent, src, dst);
        }

        return result;
    }

// ─────────────────────────────────────────────────────────────────────────────
// findShortestPathByLabel – Lookup by machine serial ID.
// ─────────────────────────────────────────────────────────────────────────────
    PathResult CoherenceChannel::findShortestPathByLabel(
            const std::string& srcLabel, const std::string& dstLabel) const {
        int srcIdx = graph_.getNodeIndex(srcLabel);
        int dstIdx = graph_.getNodeIndex(dstLabel);
        if (srcIdx == -1) {
            printError("Source machine not found: " + srcLabel);
            return PathResult{};
        }
        if (dstIdx == -1) {
            printError("Destination machine not found: " + dstLabel);
            return PathResult{};
        }
        return findShortestPath(srcIdx, dstIdx);
    }

// ─────────────────────────────────────────────────────────────────────────────
// getAllShortestPaths – SSSP from source to all nodes. O((V + E) log V).
// ─────────────────────────────────────────────────────────────────────────────
    std::vector<PathResult> CoherenceChannel::getAllShortestPaths(int source) const {
        std::vector<int> dist, parent;
        dijkstra(source, dist, parent);

        std::vector<PathResult> results;
        for (int dst = 0; dst < graph_.getNodeCount(); ++dst) {
            if (dst == source) continue;
            PathResult r;
            r.source      = source;
            r.destination = dst;
            r.totalLatency = dist[dst];
            r.reachable    = (dist[dst] < INF_LATENCY);
            if (r.reachable) {
                r.path = reconstructPath(parent, source, dst);
            }
            results.push_back(r);
        }
        return results;
    }

// ─────────────────────────────────────────────────────────────────────────────
// sendCoherenceMessage – Route and display a coherence message.
// ─────────────────────────────────────────────────────────────────────────────
    void CoherenceChannel::sendCoherenceMessage(int src, int dst,
                                                 const std::string& msgType,
                                                 int blockId) const {
        PathResult result = findShortestPath(src, dst);

        std::cout << "\n" << Color::BOLD_MAGENTA
                  << "  ── Coherence Message ──────────────────────\n"
                  << Color::RESET
                  << "  Type    : " << Color::YELLOW << msgType << Color::RESET << "\n"
                  << "  Block   : " << blockId << "\n"
                  << "  From    : " << graph_.getLabel(src) << "\n"
                  << "  To      : " << graph_.getLabel(dst) << "\n";

        if (!result.reachable) {
            printError("  No path found! Nodes are unreachable.");
            return;
        }

        std::cout << "  Latency : " << Color::GREEN
                  << result.totalLatency << " ms" << Color::RESET << "\n"
                  << "  Route   : ";

        for (int i = 0; i < static_cast<int>(result.path.size()); ++i) {
            std::cout << Color::CYAN << graph_.getLabel(result.path[i]) << Color::RESET;
            if (i + 1 < static_cast<int>(result.path.size()))
                std::cout << " → ";
        }
        std::cout << "\n"
                  << Color::BOLD_MAGENTA
                  << "  ────────────────────────────────────────────\n"
                  << Color::RESET;
    }

// ─────────────────────────────────────────────────────────────────────────────
// broadcastInvalidate – Send invalidation to all sharers.
// ─────────────────────────────────────────────────────────────────────────────
    void CoherenceChannel::broadcastInvalidate(int src,
                                                const std::vector<int>& sharers,
                                                int blockId) const {
        printSubHeader("Coherence Broadcast – INVALIDATE Block " +
                       std::to_string(blockId));

        if (sharers.empty()) {
            printInfo("No sharers to invalidate.");
            return;
        }

        int totalMessages = 0;
        for (int sharer : sharers) {
            if (sharer == src) continue;
            sendCoherenceMessage(src, sharer, "INVALIDATE", blockId);
            ++totalMessages;
        }
        printSuccess("Invalidation broadcast complete. Messages sent: " +
                     std::to_string(totalMessages));
    }

// ─────────────────────────────────────────────────────────────────────────────
// displayPath
// ─────────────────────────────────────────────────────────────────────────────
    void CoherenceChannel::displayPath(const PathResult& result) const {
        printSubHeader("Shortest Path Result");
        std::cout << "  Source      : " << graph_.getLabel(result.source) << "\n"
                  << "  Destination : " << graph_.getLabel(result.destination) << "\n";

        if (!result.reachable) {
            printError("  No path exists between these nodes.");
            return;
        }

        std::cout << "  Total Cost  : " << Color::GREEN
                  << result.totalLatency << " ms" << Color::RESET << "\n"
                  << "  Hops        : " << (result.path.size() - 1) << "\n"
                  << "  Path        : ";

        for (int i = 0; i < static_cast<int>(result.path.size()); ++i) {
            std::cout << Color::CYAN << graph_.getLabel(result.path[i]) << Color::RESET;
            if (i + 1 < static_cast<int>(result.path.size())) {
                int lat = graph_.getLatency(result.path[i], result.path[i + 1]);
                std::cout << " --[" << lat << "ms]--> ";
            }
        }
        std::cout << "\n";
    }

// ─────────────────────────────────────────────────────────────────────────────
// displayAllPaths – SSSP table from source.
// ─────────────────────────────────────────────────────────────────────────────
    void CoherenceChannel::displayAllPaths(int source) const {
        printHeader("ALL SHORTEST PATHS  [Dijkstra's Algorithm]");
        std::cout << "  Source Node: " << Color::CYAN
                  << graph_.getLabel(source) << Color::RESET << "\n\n";

        auto results = getAllShortestPaths(source);

        std::cout << Color::BOLD_CYAN
                  << std::left
                  << std::setw(14) << "Destination"
                  << std::setw(10) << "Latency"
                  << std::setw(6)  << "Hops"
                  << "Path\n"
                  << Color::RESET;
        printSeparator('-', 70);

        for (const auto& r : results) {
            std::cout << std::left
                      << std::setw(14) << graph_.getLabel(r.destination);
            if (!r.reachable) {
                std::cout << Color::RED << std::setw(10) << "UNREACHABLE" << Color::RESET << "\n";
                continue;
            }
            std::cout << std::setw(10) << (std::to_string(r.totalLatency) + "ms")
                      << std::setw(6)  << (r.path.size() - 1);
            for (int i = 0; i < static_cast<int>(r.path.size()); ++i) {
                std::cout << graph_.getLabel(r.path[i]);
                if (i + 1 < static_cast<int>(r.path.size())) std::cout << "→";
            }
            std::cout << "\n";
        }
    }

// ─────────────────────────────────────────────────────────────────────────────
// Utility
// ─────────────────────────────────────────────────────────────────────────────
    int CoherenceChannel::getMinLatency(int src, int dst) const {
        return findShortestPath(src, dst).totalLatency;
    }

    bool CoherenceChannel::isReachable(int src, int dst) const {
        return findShortestPath(src, dst).reachable;
    }

} // namespace CacheSync
