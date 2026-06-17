/*
 * =============================================================================
 * FILE        : ClusterGraph.h
 * MODULE      : Clustering Infrastructure
 * DSA USED    : Graph – Adjacency List (vector<vector<pair<int,int>>>)
 * PURPOSE     : Model the physical network topology of the machine cluster
 *               with latency and bandwidth as edge weights.
 *
 * WHY ADJACENCY LIST:
 *   - Cluster networks are SPARSE — each node connects to few neighbors.
 *   - Space: O(V + E) vs O(V²) for adjacency matrix.
 *   - Neighbor iteration: O(degree) — efficient for Dijkstra.
 *   - Dynamic node addition/removal as cluster membership changes.
 *
 * EDGE STRUCTURE: Each edge stores (neighbor, latency, bandwidth).
 *   Dijkstra uses latency as the edge weight.
 *
 * COMPLEXITY:
 *   - addNode()       → O(1)
 *   - addEdge()       → O(1)
 *   - removeEdge()    → O(degree)
 *   - getNeighbors()  → O(1)
 *   - display()       → O(V + E)
 * =============================================================================
 */

#pragma once
#ifndef CLUSTER_GRAPH_H
#define CLUSTER_GRAPH_H

#include "../common/types.h"
#include "../common/utils.h"
#include <vector>
#include <string>
#include <iostream>

namespace CacheSync {

// ─────────────────────────────────────────────────────────────────────────────
// EDGE: Weighted connection between two cluster nodes
// ─────────────────────────────────────────────────────────────────────────────
    struct Edge {
        int neighbor;    // Destination node index
        int latency;     // Transmission latency in ms (Dijkstra weight)
        int bandwidth;   // Bandwidth in Mbps (informational)

        Edge(int n, int lat, int bw = 100)
            : neighbor(n), latency(lat), bandwidth(bw) {}
    };

// ─────────────────────────────────────────────────────────────────────────────
// CLASS: ClusterGraph
// Directed weighted graph using Adjacency List representation.
// ─────────────────────────────────────────────────────────────────────────────
    class ClusterGraph {
    private:
        // KEY DSA: Adjacency List — adjList_[i] = list of edges from node i
        std::vector<std::vector<Edge>> adjList_;
        std::vector<std::string>       nodeLabels_;   // node index → serial ID
        int                            nodeCount_;
        bool                           directed_;     // false = undirected

    public:
        explicit ClusterGraph(bool directed = false);
        ~ClusterGraph() = default;

        // ── Node Operations ───────────────────────────────────────────────────

        /**
         * addNode – Add a new cluster node with a label.
         * Time: O(1)   Space: O(1)
         */
        int  addNode(const std::string& label);

        /**
         * removeNode – Remove a node and all its edges.
         * Time: O(V + E)
         */
        bool removeNode(int nodeIndex);

        // ── Edge Operations ───────────────────────────────────────────────────

        /**
         * addEdge – Add a weighted edge (latency + bandwidth).
         * If undirected, adds both directions.
         * Time: O(1)
         */
        bool addEdge(int src, int dst, int latency, int bandwidth = 100);

        /**
         * removeEdge – Remove edge between src and dst.
         * Time: O(degree)
         */
        bool removeEdge(int src, int dst);

        bool   hasEdge(int src, int dst) const;
        int    getLatency(int src, int dst) const;

        // ── Queries ───────────────────────────────────────────────────────────
        int    getNodeCount()   const { return nodeCount_; }
        int    getEdgeCount()   const;
        const  std::vector<Edge>& getNeighbors(int node) const;
        std::string getLabel(int node) const;
        int    getNodeIndex(const std::string& label) const;
        bool   isValidNode(int node) const;

        /**
         * getAdjList – Returns the full adjacency list (for Dijkstra).
         */
        const std::vector<std::vector<Edge>>& getAdjList() const { return adjList_; }

        // ── Display ───────────────────────────────────────────────────────────
        void display()              const;
        void displayAdjMatrix()     const;   // Shows as matrix for comparison

        // ── Persistence ───────────────────────────────────────────────────────
        bool saveToFile(const std::string& filename)  const;
        bool loadFromFile(const std::string& filename);
    };

} // namespace CacheSync

#endif // CLUSTER_GRAPH_H
