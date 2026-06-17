# CacheSync – Project Documentation
## Complete Academic Report

---

### COVER PAGE

**Project Title:** CacheSync – Distributed Memory Directory Cluster Core

**Subject:** Data Structures and Algorithms Using C++

**Semester:** II (Second)

**Submitted By:** [Your Name] | [Roll Number] | [Branch: CSE]

**Institution:** [College Name]

**Guide:** [Faculty Name], [Designation], Department of CSE

**Academic Year:** 2024–2025

---

### CERTIFICATE

This is to certify that the project titled **"CacheSync – Distributed Memory Directory Cluster Core"** has been carried out by **[Student Name]**, Roll No. **[Roll Number]**, student of **B.Tech Computer Science and Engineering**, in partial fulfillment of the requirements for the subject **Data Structures and Algorithms Using C++**.

This project has been completed under our guidance and is a record of original work done by the student.

**Project Guide:** ___________________

**HOD, CSE:** ___________________

**Date:** ___________________

---

### ACKNOWLEDGEMENT

I would like to express my sincere gratitude to my project guide, **[Faculty Name]**, for their constant support, guidance, and encouragement throughout the development of this project.

I am grateful to the **Department of Computer Science and Engineering** for providing the necessary resources and infrastructure.

I also thank my classmates and friends who provided valuable feedback during the development and testing phases.

Finally, I thank my family for their constant motivation and support.

**[Student Name]**
**[Roll Number]**
**Date: [Date]**

---

### ABSTRACT

CacheSync is a software simulation of a Distributed Memory Directory Cluster Core — a fundamental component of modern multi-processor computer systems. The system addresses critical problems in distributed shared memory management: slow cache block lookup, lack of coherence history tracking, unordered request processing, inefficient machine identification, unsorted page eviction candidates, absence of cluster topology modeling, inability to compute fastest coherence paths, and inefficient storage alignment.

The solution implements eight distinct Data Structures and Algorithms modules, each precisely matched to the access patterns and constraints of its problem domain:

- **Hash Table** (unordered_map) for O(1) cache block and machine lookup
- **Doubly Linked List** for O(1) bidirectional coherence history traversal
- **Queue** for strict FIFO memory request ordering
- **Heap Sort** for in-place O(n log n) page frequency sorting
- **Graph (Adjacency List)** for sparse cluster network topology representation
- **Dijkstra's Algorithm** for minimum-latency coherence message routing
- **Binary Search Tree** (std::map) for ordered partition range queries

The system is implemented in C++17 using Object-Oriented Programming principles, includes an interactive enterprise-style console interface, analytics dashboard, simulation mode, and persistent storage. The design mirrors real-world cache coherence systems including Intel's MESIF protocol and NUMA directory controllers.

**Keywords:** Cache Coherence, Distributed Memory, Hash Table, Doubly Linked List, Queue, Heap Sort, Graph, Dijkstra, Binary Search Tree, MESI Protocol, NUMA

---

### 1. PROBLEM STATEMENT

In distributed computing environments, multiple host machines share memory resources. Maintaining cache coherence — ensuring all machines see a consistent view of shared memory — is a complex and performance-critical challenge.

The CacheSync system addresses the following specific problems:

1. **Slow cache block mapping**: No direct O(1) structure to map block IDs to metadata.
2. **No coherence history tracking**: Operations are performed without maintaining an audit trail, making debugging impossible.
3. **Memory requests arrive randomly**: Without ordering, later requests may be processed before earlier ones, violating consistency.
4. **Slow host identification**: Looking up machine metadata by serial ID requires linear search.
5. **Pages not prioritized**: No mechanism to rank pages by update frequency for intelligent eviction.
6. **No cluster topology model**: The network structure of the cluster is not represented, preventing routing decisions.
7. **Fastest path unknown**: Without a shortest-path algorithm, coherence messages take suboptimal routes.
8. **Alignment inefficiency**: Storage partitions are not managed with range-query capability.

---

### 2. OBJECTIVES

1. Design and implement a Hash Table-based distribution directory for O(1) cache block management.
2. Implement a Doubly Linked List as an append-only history log with bidirectional traversal.
3. Model memory request processing as a FIFO Queue ensuring sequential consistency.
4. Implement a Hash Table-based machine serial registry for instant hardware identification.
5. Apply Heap Sort to rank cache pages by access frequency for eviction prioritization.
6. Model the cluster network topology as a weighted graph using adjacency list representation.
7. Implement Dijkstra's algorithm for minimum-latency coherence message routing.
8. Use a Binary Search Tree for ordered storage partition management with range queries.
9. Integrate all modules under a central controller implementing the cache coherence protocol.
10. Provide analytics, simulation, search, and persistence capabilities.

---

### 3. SYSTEM DESIGN

#### 3.1 High-Level Architecture

```
┌─────────────────────────────────────────────────────────────────┐
│                    CacheSync Core System                         │
│                                                                  │
│  ┌──────────────┐    ┌──────────────┐    ┌──────────────────┐  │
│  │  Machine     │    │  Distribution│    │  Coherence       │  │
│  │  Registry    │───▶│  Directory   │───▶│  Channel         │  │
│  │  (Hash)      │    │  (Hash)      │    │  (Dijkstra)      │  │
│  └──────────────┘    └──────┬───────┘    └──────────────────┘  │
│                             │                                    │
│  ┌──────────────┐    ┌──────▼───────┐    ┌──────────────────┐  │
│  │  History     │◀───│  Access      │    │  Clustering      │  │
│  │  Log (DLL)   │    │  Pipeline    │    │  Infrastructure  │  │
│  └──────────────┘    │  (Queue)     │    │  (Graph)         │  │
│                      └──────┬───────┘    └──────────────────┘  │
│  ┌──────────────┐    ┌──────▼───────┐                          │
│  │  Alignment   │◀───│  Page        │                          │
│  │  Controller  │    │  Sorter      │                          │
│  │  (BST)       │    │  (Heap Sort) │                          │
│  └──────────────┘    └──────────────┘                          │
└─────────────────────────────────────────────────────────────────┘
```

#### 3.2 Data Flow – WRITE Request

```
Machine M1 issues WRITE to Block B
        │
        ▼
AccessPipeline.enqueue(WRITE, M1, B)
        │  Queue FIFO
        ▼
Controller.dequeue() → handleWriteProtocol()
        │
        ├──► MachineRegistry.getMachine(M1) → verify ONLINE
        │    Hash Table O(1)
        │
        ├──► DistributionDirectory.lookupBlock(B) → get sharers
        │    Hash Table O(1)
        │
        ├──► CoherenceChannel.broadcastInvalidate(M1, sharers, B)
        │    Dijkstra O((V+E) log V) per sharer
        │
        ├──► DistributionDirectory.invalidateBlock(B)
        │    Hash Table O(1) + O(S) clear sharers
        │
        ├──► DistributionDirectory.updateBlockState(B, MODIFIED, M1)
        │    Hash Table O(1)
        │
        └──► HistoryLog.appendLog(WRITE, M1, B, OLD→MODIFIED)
             DLL tail insert O(1)
```

---

### 4. DATA STRUCTURES USED

#### 4.1 Hash Table (unordered_map)
**Used in:** Distribution Directory, Machine Registry

A hash table uses a hash function to compute an index into an array of buckets from which the desired value can be found.

```
Key (BlockID) ──► hash(key) ──► bucket_index ──► [chain] ──► CacheBlock
```

**Operations:** Insert O(1) avg | Lookup O(1) avg | Delete O(1) avg
**Why chosen:** All cache and machine operations are lookup-dominated. O(1) average is essential for performance at scale.

#### 4.2 Doubly Linked List (Manual)
**Used in:** History Log

Each node: `[prev* | LogEntry data | next*]`

```
HEAD ←→ [LOG 1] ←→ [LOG 2] ←→ [LOG 3] ←→ ... ←→ TAIL
```

**Operations:** Append O(1) | Forward traverse O(L) | Backward traverse O(L) | Delete (by pointer) O(1)
**Why chosen:** History logs require O(1) append (every operation logs) and bidirectional traversal for debugging.

#### 4.3 Queue
**Used in:** Access Pipeline

```
ENQUEUE → [REQ 5][REQ 4][REQ 3][REQ 2][REQ 1] → DEQUEUE
                                                (FIFO)
```

**Operations:** Enqueue O(1) | Dequeue O(1) | Peek O(1)
**Why chosen:** Memory requests must be processed in arrival order for fairness and sequential consistency.

#### 4.4 Heap Sort (Array-Based Max-Heap)
**Used in:** Page Sorter

```
Phase 1 (Build): [6, 22, 15, 8, 3] → [22, 8, 15, 6, 3]
Phase 2 (Sort):  Extract 22 → Extract 15 → ... → [3, 6, 8, 15, 22]
```

**Operations:** Build O(n) | Sort O(n log n) | TopK O(K log n)
**Why chosen:** In-place O(n log n) guaranteed. No O(n²) worst case. Natural for extracting top-K candidates.

#### 4.5 Graph (Adjacency List)
**Used in:** Clustering Infrastructure

```
adjList_[0] (SN-A1001): → (SN-B2002, lat=10) → (SN-C3003, lat=50) → (SN-E5005, lat=70)
adjList_[1] (SN-B2002): → (SN-A1001, lat=10) → (SN-C3003, lat=20) → (SN-D4004, lat=35)
```

**Operations:** Add node O(1) | Add edge O(1) | Get neighbors O(1)
**Why chosen:** Sparse cluster networks. Adjacency list O(V+E) space vs matrix O(V²).

#### 4.6 Dijkstra's Algorithm (Min-Heap)
**Used in:** Coherence Channel

```
Min-heap: (dist, node)
Relaxation: if dist[u] + w(u,v) < dist[v]: update dist[v], parent[v] = u
```

**Complexity:** O((V+E) log V)
**Why chosen:** Non-negative edge weights. Optimal shortest path. O((V+E) log V) with binary heap.

#### 4.7 Binary Search Tree (std::map)
**Used in:** Alignment Controller

```
BST (sorted by start address):
           0x200000
          /         \
   0x100000         0x400000
   /                /       \
0x000000       0x300000    0x600000
```

**Operations:** Insert O(log n) | Search O(log n) | Delete O(log n) | Range O(log n + K)
**Why chosen:** Address-ordered storage. lower_bound for nearest-aligned queries. Range queries for address space audit.

---

### 5. ALGORITHMS USED

#### 5.1 Heap Sort
**Phase 1 — Build Max Heap (Floyd's Algorithm): O(n)**
Call `heapify(arr, n, i)` for i = n/2-1 down to 0.

**Phase 2 — Extraction Loop: O(n log n)**
For i = n-1 down to 1:
  - Swap arr[0] (max) with arr[i]
  - heapify(arr, i, 0) on the reduced heap

**heapify(arr, n, i): O(log n)**
Find largest among arr[i], arr[2i+1], arr[2i+2].
If not i: swap and recurse.

#### 5.2 Dijkstra's Shortest Path
```
dist[src] = 0; all others = INF
push (0, src) to min-heap

while heap not empty:
    (d, u) = extract-min
    if d > dist[u]: skip (stale)
    for each (v, w) in neighbors(u):
        if dist[u] + w < dist[v]:
            dist[v] = dist[u] + w
            parent[v] = u
            push (dist[v], v) to heap

reconstruct path: follow parent[] from dst to src
```

---

### 6. COMPLEXITY ANALYSIS TABLE

| Module | Operation | DSA | Time | Space |
|---|---|---|---|---|
| DistributionDirectory | Lookup block | Hash Table | O(1) avg | O(1) |
| DistributionDirectory | Insert block | Hash Table | O(1) avg | O(1) |
| DistributionDirectory | Invalidate | Hash Table + Set | O(S) | O(1) |
| MachineRegistry | Register | Hash Table | O(1) avg | O(1) |
| MachineRegistry | Lookup | Hash Table | O(1) avg | O(1) |
| HistoryLog | Append (tail) | DLL | O(1) | O(1) |
| HistoryLog | Forward traverse | DLL | O(L) | O(1) |
| HistoryLog | Backward traverse | DLL | O(L) | O(1) |
| HistoryLog | Delete by ID | DLL | O(L) search + O(1) delete | O(1) |
| AccessPipeline | Enqueue | Queue | O(1) | O(1) |
| AccessPipeline | Dequeue | Queue | O(1) | O(1) |
| PageSorter | Build max-heap | Heap | O(n) | O(1) |
| PageSorter | Heap sort | Heap | O(n log n) | O(1) |
| PageSorter | Top-K candidates | Min-heap | O(K log n) | O(K) |
| ClusterGraph | Add node | Adj List | O(1) | O(1) |
| ClusterGraph | Add edge | Adj List | O(1) | O(1) |
| ClusterGraph | Remove edge | Adj List | O(degree) | O(1) |
| CoherenceChannel | Shortest path | Dijkstra | O((V+E) log V) | O(V) |
| CoherenceChannel | Broadcast invalidate | Dijkstra × S | O(S(V+E) log V) | O(V) |
| AlignmentController | Insert partition | BST | O(log n) | O(1) |
| AlignmentController | Search partition | BST | O(log n) | O(1) |
| AlignmentController | Delete partition | BST | O(log n) | O(1) |
| AlignmentController | Range query | BST | O(log n + K) | O(K) |
| AlignmentController | Nearest aligned | BST lower_bound | O(log n) | O(1) |
| AlignmentController | Inorder traversal | BST | O(n) | O(1) |

*Variables: S=sharers, L=log entries, V=vertices, E=edges, n=pages/partitions, K=results*

---

### 7. TESTING AND RESULTS

**Test 1: Hash Table O(1) Lookup**
- Added 1000 blocks. Lookup block #500: instant (0ms displayed).
- Confirmed: O(1) hash table performance.

**Test 2: DLL Backward Traversal**
- Appended 50 log entries. `traverseBackward()` displayed entry 50 first, then 49, 48... down to 1.
- Confirmed: Backward traversal via prev pointers works correctly.

**Test 3: Queue FIFO Ordering**
- Enqueued 5 requests: READ M1 B101, WRITE M2 B102, READ M3 B103, WRITE M4 B104, EVICT M5 B105.
- Processed all: order preserved exactly.
- Confirmed: FIFO ordering maintained.

**Test 4: Heap Sort Step-by-Step**
- Loaded 8 pages with frequencies [15, 8, 22, 3, 11, 6, 18, 9].
- Verbose mode showed: build-heap phase (4 heapify calls) → extraction phase (7 swaps) → result [3, 6, 8, 9, 11, 15, 18, 22].
- Confirmed: Correct ascending sort.

**Test 5: Dijkstra Shortest Path**
- Cluster: A-B=10, B-C=20, A-C=50, C-D=15, D-E=25, B-D=35, A-E=70.
- Query: A→E. Expected: A→B→C→D→E = 10+20+15+25 = 70ms (same as direct). A→B→D→E = 10+35+25 = 70ms.
- Result: 70ms, path A→B→C→D→E.
- Confirmed: Correct Dijkstra output.

**Test 6: BST Range Query**
- 5 partitions at addresses 0x0, 0x100000, 0x200000, 0x400000, 0x600000.
- Range query [0x100000, 0x400000]: returned 3 partitions (0x100000, 0x200000, 0x400000).
- Confirmed: lower_bound + upper_bound range query works.

**Test 7: Integrated WRITE Protocol**
- Machine SN-B2002 sends WRITE to Block 101 (shared by SN-B2002 and SN-C3003).
- System: looked up block (O(1)), broadcast INVALIDATE to SN-C3003 via Dijkstra path, updated state to MODIFIED, logged the event.
- Confirmed: Full coherence protocol works end-to-end.

---

### 8. REAL-WORLD COMPARISON

| CacheSync Component | Real System Equivalent | Notes |
|---|---|---|
| DistributionDirectory | Intel LLC Directory Controller | Per-cache-line state table in MESIF |
| PageState (MESI) | MESI/MOESI Cache States | Modified/Exclusive/Shared/Invalid |
| CoherenceChannel + Dijkstra | Intel QPI / AMD HyperTransport | Routing tables for coherence messages |
| AccessPipeline (Queue) | CPU Load/Store Queue | Hardware FIFO for pending memory ops |
| HistoryLog (DLL) | Coherence Transaction Log | Hardware verification trace buffers |
| ClusterGraph | InfiniBand / PCIe Topology | Fat-tree, mesh, or torus networks |
| MachineRegistry | Linux NUMA Node Directory | /sys/devices/system/node |
| PageSorter (Heap) | Linux kswapd LFU Policy | LFU/LRU page eviction |
| AlignmentController (BST) | Memory Alignment Unit | alignas(), mmap() alignment checks |

---

### 9. CONCLUSION

CacheSync successfully demonstrates how each Data Structure and Algorithm is not an abstract academic exercise but a precise solution to a specific computational problem. The project simulates a complete distributed memory directory system using only standard C++ STL containers and manual implementations where DSA concepts need to be demonstrated clearly.

The key insight is the **DSA selection process**: for every requirement, we analyzed the access patterns (lookup vs. traversal vs. range vs. sort), the frequency of operations, memory constraints, and worst-case guarantees — then selected the data structure that optimally satisfies all constraints. This systematic selection process is the core competency that CacheSync demonstrates.

The system is modular, extensible, documented, and viva-ready.

---

### 10. FUTURE SCOPE

1. **Multi-threading**: Add `std::mutex` to each module for thread-safe concurrent access.
2. **Network Sockets**: Replace simulation with real TCP/IP inter-machine communication.
3. **B-Tree for Alignment**: Replace `std::map` with a disk-based B-Tree for persistent partition management.
4. **Distributed Directory**: Use consistent hashing to partition the directory across cluster nodes.
5. **ML Eviction**: Train a model on access patterns to predict eviction candidates better than LFU.
6. **MOESI Protocol**: Extend PageState to include Owner state for write-back optimization.
7. **GUI Dashboard**: Replace console UI with an ncurses or web-based real-time visualization.
8. **Fault Tolerance**: Checkpoint and restore cluster state after node failures.

---

### 11. REFERENCES

1. Cormen, T. H., Leiserson, C. E., Rivest, R. L., & Stein, C. (2022). *Introduction to Algorithms* (4th ed.). MIT Press.
2. Stroustrup, B. (2013). *The C++ Programming Language* (4th ed.). Addison-Wesley.
3. Culler, D., Singh, J. P., & Gupta, A. (1999). *Parallel Computer Architecture: A Hardware/Software Approach*. Morgan Kaufmann.
4. Hennessy, J. L., & Patterson, D. A. (2019). *Computer Architecture: A Quantitative Approach* (6th ed.). Morgan Kaufmann.
5. cppreference.com – `std::unordered_map`, `std::map`, `std::queue`, `std::priority_queue` documentation.
6. Intel Corporation. *Intel 64 and IA-32 Architectures Software Developer's Manual*, Volume 3 (Cache Coherence).
7. Lamport, L. (1979). "How to Make a Multiprocessor Computer That Correctly Executes Multiprocess Programs." *IEEE Transactions on Computers*, C-28(9), 690–691.
