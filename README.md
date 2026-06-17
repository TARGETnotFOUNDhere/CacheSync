# CacheSync – Distributed Memory Directory Cluster Core

> B.Tech CSE | DSA Using C++ | Semester II Project

---

## Project Title
**CacheSync: Distributed Memory Directory Cluster Core**

---

## Problem Statement

CacheSync is a distributed computing system where multiple host machines share memory resources and must keep their cache directories consistent. The existing system suffers from:

- Slow cache block mapping (no direct lookup structure)
- No coherence history tracking (no audit trail)
- Memory requests arriving randomly with no ordering
- Slow host identification at scale
- Pages not prioritized by update frequency
- No cluster topology model
- No way to determine fastest coherence update path
- Inefficient storage partition alignment

---

## Objectives

1. Implement O(1) cache block lookup using Hash Tables
2. Track all coherence operations with bidirectional traversal using a Doubly Linked List
3. Guarantee FIFO request processing with a Queue
4. Enable instant machine identification using a Hash Table
5. Sort pages by access frequency using Heap Sort
6. Model cluster network topology using a Graph (Adjacency List)
7. Compute minimum-latency coherence routes using Dijkstra's Algorithm
8. Manage storage partitions with range queries using a Binary Search Tree

---

## Features

- **8 core DSA modules**, each independently operable
- **Interactive enterprise-style console menu**
- **Analytics Dashboard** with utilization bars and system health
- **Simulation Mode** – generates random requests, accesses, invalidations
- **Global Search** across blocks, machines, and log entries
- **Persistent Storage** – save/load all system state to/from files
- **Color-coded terminal UI** for clear output readability
- **Step-by-step Heap Sort trace** for academic demonstration
- **Full Dijkstra path reconstruction** with hop-by-hop display
- **BST inorder traversal** with gap analysis between partitions

---

## System Architecture

```
┌─────────────────────────────────────────────────────────┐
│                  CacheSyncController                     │
│               (Central Orchestrator)                     │
├──────┬──────┬───────┬────────┬────────┬────────┬────────┤
│ Dir  │ Reg  │  Log  │  Pipe  │ Sorter │ Graph  │  BST   │
│Hash  │Hash  │  DLL  │ Queue  │  Heap  │ AdjLst │ map<>  │
└──────┴──────┴───────┴────────┴────────┴────┬───┴────────┘
                                              │
                                      CoherenceChannel
                                       (Dijkstra on Graph)
```

---

## Data Structures Used

| Module | Data Structure | C++ Implementation |
|---|---|---|
| Distribution Directory | Hash Table | `unordered_map<int, CacheBlock>` |
| History Log | Doubly Linked List | Manual Node* implementation |
| Access Pipeline | Queue (FIFO) | `std::queue<AccessRequest>` |
| Machine Registry | Hash Table | `unordered_map<string, MachineInfo>` |
| Page Sorter | Heap (Max-Heap) | Manual array-based heap |
| Cluster Infrastructure | Graph (Adj List) | `vector<vector<Edge>>` |
| Coherence Channel | Min-Heap for Dijkstra | `priority_queue<pair<int,int>, greater<>>` |
| Alignment Controller | BST | `std::map<int, PartitionRecord>` |

---

## Algorithms Used

| Algorithm | Module | Purpose |
|---|---|---|
| Hash Function (default) | Directory, Registry | O(1) insert/lookup/delete |
| Doubly Linked List Ops | History Log | O(1) append, O(1) delete with pointer |
| FIFO Queue | Access Pipeline | Strict arrival-order processing |
| Floyd's Heap Construction | Page Sorter | O(n) build, O(n log n) sort |
| Heapify (Sift-Down) | Page Sorter | Maintain heap property recursively |
| Adjacency List Traversal | Cluster Graph | O(V+E) space, O(degree) neighbor access |
| Dijkstra's SSSP | Coherence Channel | O((V+E) log V) minimum-latency routing |
| BST lower_bound | Alignment Controller | O(log n) nearest-aligned-address query |

---

## Why Each DSA Was Chosen

### Hash Table (unordered_map)
Every cache operation (read/write/invalidate) requires a block lookup. Hash tables provide O(1) average-case performance. An ordered map or list would create bottlenecks at scale. Real NUMA directory controllers use exactly this structure.

### Doubly Linked List
Coherence logs must be appended in O(1) and read both forward (audit) and backward (rollback investigation). The `prev` pointer is the key advantage — backward traversal is impossible with a singly linked list or array without extra passes.

### Queue (FIFO)
Memory requests must be processed in arrival order to maintain sequential consistency. A queue guarantees no request is skipped while later ones are served. This directly mirrors real CPU load/store queues.

### Heap Sort
In-place sorting with O(n log n) guaranteed worst case. No additional memory needed. The max-heap structure naturally exposes the top-K eviction candidates without a full sort. OS page replacement algorithms work on the same principle.

### Graph (Adjacency List)
Cluster networks are sparse — each machine connects to a small number of peers. Adjacency list uses O(V+E) space vs O(V²) for a matrix. This makes Dijkstra traversal efficient since it only visits actual edges.

### Dijkstra's Algorithm
All network latencies are non-negative. Dijkstra with a min-heap gives the provably optimal O((V+E) log V) solution. The priority queue's greedy extraction ensures the shortest path is found without examining all paths exhaustively.

### Binary Search Tree (std::map)
Storage partitions are identified by start address. BST keeps keys sorted automatically, enabling: O(log n) range queries, O(log n) nearest-boundary lookup via `lower_bound`, and natural inorder traversal for address-space audits. An `unordered_map` cannot support any of these operations efficiently.

---

## Complexity Analysis

| Operation | DSA | Time | Space |
|---|---|---|---|
| Block lookup | Hash Table | O(1) avg | O(1) |
| Block insert | Hash Table | O(1) avg | O(1) |
| Log append | DLL tail insert | O(1) | O(1) |
| Log backward traversal | DLL prev pointer | O(L) | O(1) |
| Arbitrary log delete | DLL pointer relink | O(1) | O(1) |
| Request enqueue | Queue push | O(1) | O(1) |
| Request dequeue | Queue pop+front | O(1) | O(1) |
| Machine lookup | Hash Table | O(1) avg | O(1) |
| Heap sort | Max-heap | O(n log n) | O(1) |
| Build max heap | Floyd's | O(n) | O(1) |
| Top-K pages | Min-heap | O(K log n) | O(K) |
| Add graph edge | Adj list push | O(1) | O(1) |
| Dijkstra SSSP | Min-heap + relax | O((V+E) log V) | O(V) |
| BST insert | Red-Black tree | O(log n) | O(1) |
| BST search | Red-Black tree | O(log n) | O(1) |
| BST range query | lower/upper bound | O(log n + K) | O(K) |
| BST inorder | In-order iteration | O(n) | O(1) |

---

## Installation

### Prerequisites
- GCC 9+ or Clang 10+ with C++17 support
- macOS, Linux, or Windows (with MinGW)

### Compilation (Manual)

```bash
g++ -std=c++17 -O2 -o CacheSync \
  main.cpp \
  src/directory/DistributionDirectory.cpp \
  src/registry/MachineRegistry.cpp \
  src/log/HistoryLog.cpp \
  src/pipeline/AccessPipeline.cpp \
  src/sorter/PageSorter.cpp \
  src/cluster/ClusterGraph.cpp \
  src/coherence/CoherenceChannel.cpp \
  src/alignment/AlignmentController.cpp \
  src/analytics/Analytics.cpp \
  src/controller/CacheSyncController.cpp
```

### Compilation (CMake)

```bash
mkdir build && cd build
cmake ..
make
```

### Execution

```bash
./CacheSync
```

---

## Sample Input / Output

**Startup:**
```
[1] Load sample data → Registers 5 machines, builds 7-edge graph,
                        adds 8 cache blocks, 5 pipeline requests,
                        5 storage partitions.
```

**Heap Sort trace (verbose mode):**
```
  Initial Array: [ 15, 8, 22, 3, 11, 6 ]
  [Step 2] Heap: [ 22, 11, 15, 3, 8, 6 ]
  Extracted max (freq=22 Block=103) → placed at index 5
  Sorted Array: [ 3, 6, 8, 11, 15, 22 ]
```

**Dijkstra path (SN-A1001 → SN-E5005):**
```
  Source      : SN-A1001
  Destination : SN-E5005
  Total Cost  : 65 ms
  Hops        : 3
  Path        : SN-A1001 --[10ms]--> SN-B2002 --[20ms]--> SN-C3003 --[15ms]--> SN-D4004 --[25ms]--> NO
```
*(shortest via A→B→C→D→E = 70ms, or A→B→D→E = 10+35+25 = 70ms, or direct A→E = 70ms)*

---

## Future Scope

1. Multi-threaded request processing with `std::mutex` protection
2. MESI/MOESI protocol state machine implementation
3. Network visualization using ncurses or a web frontend
4. Distributed version using sockets (TCP/IP)
5. Machine learning–based eviction prediction
6. Persistent B-Tree for alignment controller (disk-based)
7. Snapshot/checkpoint support for fault tolerance

---

## Conclusion

CacheSync demonstrates how 8 fundamental Data Structures and Algorithms solve real distributed systems problems. Each DSA choice is justified by the access patterns and constraints of the problem, mirroring design decisions made in production systems like Intel's MESIF coherence protocol, Linux's kswapd, and NUMA memory controllers.

---

## License

MIT License – See `LICENSE` file.
