/*
 * =============================================================================
 * FILE        : ClusterGraph.cpp
 * MODULE      : Clustering Infrastructure
 * DSA         : Graph – Adjacency List
 * =============================================================================
 */

#include "../../include/cluster/ClusterGraph.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <stdexcept>

namespace CacheSync {

    ClusterGraph::ClusterGraph(bool directed)
        : nodeCount_(0), directed_(directed) {}

// ─────────────────────────────────────────────────────────────────────────────
// addNode – O(1)
// ─────────────────────────────────────────────────────────────────────────────
    int ClusterGraph::addNode(const std::string& label) {
        adjList_.emplace_back();           // new empty adjacency list
        nodeLabels_.push_back(label);
        int idx = nodeCount_++;
        printSuccess("Node added: [" + std::to_string(idx) + "] " + label);
        return idx;
    }

// ─────────────────────────────────────────────────────────────────────────────
// removeNode – O(V + E)
// ─────────────────────────────────────────────────────────────────────────────
    bool ClusterGraph::removeNode(int nodeIndex) {
        if (!isValidNode(nodeIndex)) {
            printError("Invalid node index: " + std::to_string(nodeIndex));
            return false;
        }
        // Remove all edges pointing TO this node from all other nodes
        for (int i = 0; i < nodeCount_; ++i) {
            if (i == nodeIndex) continue;
            auto& edges = adjList_[i];
            edges.erase(std::remove_if(edges.begin(), edges.end(),
                [nodeIndex](const Edge& e){ return e.neighbor == nodeIndex; }),
                edges.end());
        }
        // Mark as removed (keep index stable — mark with empty label)
        adjList_[nodeIndex].clear();
        nodeLabels_[nodeIndex] = "[REMOVED]";
        printSuccess("Node " + std::to_string(nodeIndex) + " removed.");
        return true;
    }

// ─────────────────────────────────────────────────────────────────────────────
// addEdge – O(1)
// ─────────────────────────────────────────────────────────────────────────────
    bool ClusterGraph::addEdge(int src, int dst, int latency, int bandwidth) {
        if (!isValidNode(src) || !isValidNode(dst)) {
            printError("Invalid node(s) for edge: " +
                       std::to_string(src) + " → " + std::to_string(dst));
            return false;
        }
        if (src == dst) {
            printError("Self-loop not allowed.");
            return false;
        }
        if (latency <= 0) {
            printError("Latency must be positive.");
            return false;
        }

        adjList_[src].emplace_back(dst, latency, bandwidth);
        if (!directed_) {
            adjList_[dst].emplace_back(src, latency, bandwidth);
        }

        printSuccess("Edge: " + nodeLabels_[src] + " ↔ " + nodeLabels_[dst] +
                     " | Latency: " + std::to_string(latency) + "ms" +
                     " | BW: " + std::to_string(bandwidth) + "Mbps");
        return true;
    }

// ─────────────────────────────────────────────────────────────────────────────
// removeEdge – O(degree)
// ─────────────────────────────────────────────────────────────────────────────
    bool ClusterGraph::removeEdge(int src, int dst) {
        if (!isValidNode(src) || !isValidNode(dst)) return false;
        auto& edges = adjList_[src];
        auto it = std::remove_if(edges.begin(), edges.end(),
            [dst](const Edge& e){ return e.neighbor == dst; });
        if (it == edges.end()) {
            printError("Edge not found: " + std::to_string(src) +
                       " → " + std::to_string(dst));
            return false;
        }
        edges.erase(it, edges.end());
        if (!directed_) {
            auto& back = adjList_[dst];
            back.erase(std::remove_if(back.begin(), back.end(),
                [src](const Edge& e){ return e.neighbor == src; }),
                back.end());
        }
        printSuccess("Edge removed: " + std::to_string(src) +
                     " ↔ " + std::to_string(dst));
        return true;
    }

// ─────────────────────────────────────────────────────────────────────────────
// Queries
// ─────────────────────────────────────────────────────────────────────────────
    bool ClusterGraph::hasEdge(int src, int dst) const {
        if (!isValidNode(src)) return false;
        for (const auto& e : adjList_[src])
            if (e.neighbor == dst) return true;
        return false;
    }

    int ClusterGraph::getLatency(int src, int dst) const {
        if (!isValidNode(src)) return INF_LATENCY;
        for (const auto& e : adjList_[src])
            if (e.neighbor == dst) return e.latency;
        return INF_LATENCY;
    }

    int ClusterGraph::getEdgeCount() const {
        int total = 0;
        for (const auto& edges : adjList_) total += static_cast<int>(edges.size());
        return directed_ ? total : total / 2;
    }

    const std::vector<Edge>& ClusterGraph::getNeighbors(int node) const {
        if (!isValidNode(node)) throw std::out_of_range("Invalid node index");
        return adjList_[node];
    }

    std::string ClusterGraph::getLabel(int node) const {
        if (node < 0 || node >= nodeCount_) return "UNKNOWN";
        return nodeLabels_[node];
    }

    int ClusterGraph::getNodeIndex(const std::string& label) const {
        for (int i = 0; i < nodeCount_; ++i)
            if (nodeLabels_[i] == label) return i;
        return -1;
    }

    bool ClusterGraph::isValidNode(int node) const {
        return node >= 0 && node < nodeCount_ &&
               nodeLabels_[node] != "[REMOVED]";
    }

// ─────────────────────────────────────────────────────────────────────────────
// display – Adjacency List visualization, O(V + E)
// ─────────────────────────────────────────────────────────────────────────────
    void ClusterGraph::display() const {
        printHeader("CLUSTER INFRASTRUCTURE  [Graph – Adjacency List]");
        if (nodeCount_ == 0) { printInfo("Graph is empty."); return; }

        std::cout << Color::BOLD_YELLOW
                  << "  Nodes: " << nodeCount_
                  << "  |  Edges: " << getEdgeCount()
                  << "  |  Type: " << (directed_ ? "Directed" : "Undirected") << "\n\n"
                  << Color::RESET;

        for (int i = 0; i < nodeCount_; ++i) {
            if (nodeLabels_[i] == "[REMOVED]") continue;
            std::cout << Color::BOLD_CYAN
                      << "  [" << std::setw(2) << i << "] "
                      << std::setw(14) << nodeLabels_[i]
                      << Color::RESET << " → ";

            if (adjList_[i].empty()) {
                std::cout << Color::WHITE << "(no connections)\n" << Color::RESET;
            } else {
                for (const auto& e : adjList_[i]) {
                    std::cout << Color::GREEN
                              << nodeLabels_[e.neighbor]
                              << Color::RESET
                              << "(lat=" << e.latency << "ms,"
                              << "bw=" << e.bandwidth << "Mbps)  ";
                }
                std::cout << "\n";
            }
        }
        printSeparator('-', 60);
    }

    void ClusterGraph::displayAdjMatrix() const {
        printSubHeader("Adjacency Matrix (Latency Values)");
        if (nodeCount_ == 0) return;
        int n = nodeCount_;

        // Header row
        std::cout << std::setw(12) << " ";
        for (int j = 0; j < n; ++j)
            std::cout << std::setw(8) << nodeLabels_[j].substr(0, 6);
        std::cout << "\n";
        printSeparator('-', 8 * n + 12);

        for (int i = 0; i < n; ++i) {
            std::cout << std::setw(12) << nodeLabels_[i].substr(0, 10);
            for (int j = 0; j < n; ++j) {
                int lat = (i == j) ? 0 : getLatency(i, j);
                if (lat == INF_LATENCY)
                    std::cout << std::setw(8) << "∞";
                else
                    std::cout << std::setw(8) << lat;
            }
            std::cout << "\n";
        }
    }

// ─────────────────────────────────────────────────────────────────────────────
// Persistence
// ─────────────────────────────────────────────────────────────────────────────
    bool ClusterGraph::saveToFile(const std::string& filename) const {
        std::ofstream f(filename);
        if (!f.is_open()) { printError("Cannot open: " + filename); return false; }
        f << nodeCount_ << "|" << (directed_ ? 1 : 0) << "\n";
        for (int i = 0; i < nodeCount_; ++i)
            f << "N|" << i << "|" << nodeLabels_[i] << "\n";
        for (int i = 0; i < nodeCount_; ++i)
            for (const auto& e : adjList_[i])
                f << "E|" << i << "|" << e.neighbor << "|"
                  << e.latency << "|" << e.bandwidth << "\n";
        f.close();
        printSuccess("Graph saved to " + filename);
        return true;
    }

    bool ClusterGraph::loadFromFile(const std::string& filename) {
        std::ifstream f(filename);
        if (!f.is_open()) { printError("Cannot open: " + filename); return false; }
        adjList_.clear(); nodeLabels_.clear(); nodeCount_ = 0;
        std::string line;
        std::getline(f, line);
        {
            std::istringstream ss(line);
            std::string tok;
            std::getline(ss, tok, '|'); int nc = std::stoi(tok);
            std::getline(ss, tok, '|'); directed_ = (std::stoi(tok) == 1);
            adjList_.resize(nc); nodeLabels_.resize(nc);
            nodeCount_ = nc;
        }
        while (std::getline(f, line)) {
            if (line.empty()) continue;
            std::istringstream ss(line);
            std::string type; std::getline(ss, type, '|');
            if (type == "N") {
                std::string idx, label;
                std::getline(ss, idx, '|');
                std::getline(ss, label, '|');
                nodeLabels_[std::stoi(idx)] = label;
            } else if (type == "E") {
                std::string src, dst, lat, bw;
                std::getline(ss, src, '|');
                std::getline(ss, dst, '|');
                std::getline(ss, lat, '|');
                std::getline(ss, bw,  '|');
                adjList_[std::stoi(src)].emplace_back(
                    std::stoi(dst), std::stoi(lat), std::stoi(bw));
            }
        }
        f.close();
        printSuccess("Graph loaded from " + filename);
        return true;
    }

} // namespace CacheSync
