/*
 * =============================================================================
 * FILE        : CoherenceChannel.h
 * MODULE      : Coherence Channel
 * DSA USED    : Dijkstra's Shortest Path Algorithm
 * STRUCTURE   : std::priority_queue (min-heap) for greedy selection
 * PURPOSE     : Find the minimum-latency route for sending coherence
 *               messages (invalidations, updates, acknowledgments).
 *
 * WHY DIJKSTRA:
 *   - All edge weights (latencies) are non-negative — Dijkstra's precondition.
 *   - O((V + E) log V) with binary heap — optimal for sparse graphs.
 *   - Produces the exact shortest path + full path reconstruction.
 *   - Real Intel QPI and AMD HyperTransport use similar routing tables.
 *
 * ALGORITHM OVERVIEW:
 *   1. Initialize dist[src] = 0, all others = INF.
 *   2. Push (0, src) into min-heap.
 *   3. While heap not empty:
 *      a. Extract node u with minimum distance.
 *      b. For each neighbor v of u:
 *         if dist[u] + weight(u,v) < dist[v]: relax, push (new_dist, v).
 *   4. Reconstruct path using parent[] array.
 *
 * COMPLEXITY:
 *   - findShortestPath() → O((V + E) log V)
 *   - broadcastInvalidate() → O(S × (V + E) log V) where S = sharer count
 * =============================================================================
 */

#pragma once
#ifndef COHERENCE_CHANNEL_H
#define COHERENCE_CHANNEL_H

#include "../common/types.h"
#include "../common/utils.h"
#include "../cluster/ClusterGraph.h"
#include <vector>
#include <string>
#include <iostream>

namespace CacheSync {

// ─────────────────────────────────────────────────────────────────────────────
// DATA MODEL: PathResult
// ─────────────────────────────────────────────────────────────────────────────
    struct PathResult {
        int              source;
        int              destination;
        int              totalLatency;         // Minimum total latency
        std::vector<int> path;                 // Sequence of node indices
        bool             reachable;

        PathResult() : source(-1), destination(-1), totalLatency(INF_LATENCY),
                       reachable(false) {}
    };

// ─────────────────────────────────────────────────────────────────────────────
// CLASS: CoherenceChannel
// ─────────────────────────────────────────────────────────────────────────────
    class CoherenceChannel {
    private:
        const ClusterGraph& graph_;     // Reference to cluster topology

        /**
         * dijkstra – Core algorithm implementation.
         * Returns distance array and parent array for path reconstruction.
         * Time: O((V + E) log V)
         */
        void dijkstra(int source,
                      std::vector<int>& dist,
                      std::vector<int>& parent) const;

        /**
         * reconstructPath – Walk parent[] from dst back to src. O(V).
         */
        std::vector<int> reconstructPath(const std::vector<int>& parent,
                                          int src, int dst) const;

    public:
        explicit CoherenceChannel(const ClusterGraph& graph);
        ~CoherenceChannel() = default;

        // ── Core Path Operations ──────────────────────────────────────────────

        /**
         * findShortestPath – Run Dijkstra from src to dst.
         * Returns PathResult with path, total latency, reachability.
         * Time: O((V + E) log V)
         */
        PathResult findShortestPath(int src, int dst) const;

        /**
         * findShortestPathByLabel – Takes machine serial IDs, converts to indices.
         */
        PathResult findShortestPathByLabel(const std::string& srcLabel,
                                            const std::string& dstLabel) const;

        /**
         * getAllShortestPaths – SSSP from a source node to all others.
         * Returns distance + path for every reachable node.
         * Time: O((V + E) log V) — single Dijkstra run.
         */
        std::vector<PathResult> getAllShortestPaths(int source) const;

        // ── Coherence Protocol Operations ─────────────────────────────────────

        /**
         * sendCoherenceMessage – Route a message to a destination.
         * Prints the full path taken.
         */
        void sendCoherenceMessage(int src, int dst,
                                   const std::string& msgType,
                                   int blockId) const;

        /**
         * broadcastInvalidate – Send invalidation to all sharers.
         * Runs Dijkstra once per sharer.
         * Time: O(S × (V + E) log V)
         */
        void broadcastInvalidate(int src,
                                  const std::vector<int>& sharers,
                                  int blockId) const;

        // ── Display ───────────────────────────────────────────────────────────
        void displayPath(const PathResult& result) const;
        void displayAllPaths(int source) const;

        // ── Utility ───────────────────────────────────────────────────────────
        int  getMinLatency(int src, int dst)  const;
        bool isReachable(int src, int dst)    const;
    };

} // namespace CacheSync

#endif // COHERENCE_CHANNEL_H
