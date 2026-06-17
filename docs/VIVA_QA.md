# CacheSync – 100 Viva Questions & Answers
## DSA Using C++ – B.Tech Examination Preparation

---

## SECTION 1: HASHING (Distribution Directory & Machine Registry)

**Q1. What is a Hash Table? Why did you use it for the Distribution Directory?**
A Hash Table maps keys to values using a hash function. For the directory, every cache operation (read/write/invalidate) requires a block lookup. The hash function converts the integer block ID to an array index, giving O(1) average lookup. Any other structure (BST, array) would be O(log n) or O(n), creating a bottleneck since lookups are the hottest operation.

**Q2. What is the time complexity of unordered_map operations?**
- Insert: O(1) average, O(n) worst case (all keys collide)
- Lookup: O(1) average, O(n) worst case
- Delete:  O(1) average, O(n) worst case
The average is O(1) because a good hash function distributes keys uniformly across buckets.

**Q3. What is a collision in hashing? How does std::unordered_map handle it?**
A collision occurs when two different keys hash to the same bucket index. `unordered_map` uses **separate chaining** — each bucket holds a linked list of (key, value) pairs. On lookup, it hashes the key to find the bucket, then linearly searches the chain for the exact key match.

**Q4. What is the difference between unordered_map and std::map?**
- `unordered_map`: Hash table. O(1) average operations. Keys are **not sorted**. Cannot do range queries.
- `std::map`: Red-Black BST. O(log n) operations. Keys are **sorted**. Supports range queries via `lower_bound` / `upper_bound`.
I used `unordered_map` for the directory and registry (only need O(1) lookup), and `std::map` for the alignment controller (need sorted order for range queries).

**Q5. What is the load factor of a hash table? Why does it matter?**
Load factor = (number of elements) / (number of buckets). When it exceeds a threshold (default 1.0 in most implementations), the table **rehashes** — doubles bucket count and reinserts all elements. This prevents chains from growing too long. I called `directory_.reserve(128)` to pre-allocate buckets and reduce rehashing.

**Q6. Why did you call reserve() on the hash table at construction?**
`reserve(n)` pre-allocates enough buckets for `n` elements, preventing rehash operations as data is inserted. Since we know the approximate number of blocks in a cluster, reserving upfront gives consistent O(1) performance without unexpected O(n) rehash pauses.

**Q7. Can you explain the hash function for integer keys?**
`std::hash<int>` typically uses the integer itself (identity hash) or a multiplication/XOR mix. For contiguous integer keys (block IDs 101, 102, 103…), this distributes uniformly. For sparse keys, it still works well since the table size is a prime or power-of-2.

**Q8. What happens when two machines have the same serial ID?**
The `registerMachine()` function checks `registry_.count(serialId)` before inserting. If a match is found, it returns `false` with a warning. The hash table itself would overwrite the value silently — this guard prevents data corruption.

---

## SECTION 2: DOUBLY LINKED LIST (History Log)

**Q9. What is a Doubly Linked List? How is it different from a singly linked list?**
A DLL has nodes where each node stores a `prev` pointer, a `next` pointer, and data. A singly linked list only has `next`. The advantage of DLL is **O(1) backward traversal** — you can follow `prev` pointers from any node without restarting from head. This is essential for rollback investigation in the log.

**Q10. Walk me through how you insert a node at the tail of the DLL.**
```
node->prev = tail_;      // new node's prev → current tail
tail_->next = node;      // current tail's next → new node
tail_ = node;            // update tail pointer to new node
```
Three pointer operations. O(1). No traversal needed because we maintain a `tail_` pointer.

**Q11. How do you delete an arbitrary node from a DLL in O(1)?**
Given a pointer to the node to delete:
```
node->prev->next = node->next;   // skip over node from left
node->next->prev = node->prev;   // skip over node from right
delete node;
```
This works in O(1) because we have direct pointers to both neighbors. With a singly linked list, you'd need to traverse to find the predecessor — O(n).

**Q12. Why is backward traversal important for a coherence history log?**
When debugging a cache inconsistency, engineers look at the most recent events first — working backward in time. "What happened right before this corruption?" The DLL tail pointer lets us start at the newest entry and follow `prev` pointers to older entries. A singly linked list would require traversing from head every time.

**Q13. What is the space complexity of your DLL implementation?**
O(L) where L = number of log entries. Each node stores: LogEntry data (O(1)) + prev pointer + next pointer. Total: O(L) nodes × O(1) per node = O(L).

**Q14. How does your log prevent unbounded growth?**
In `appendLog()`, after inserting, I check: `if (size_ > MAX_LOG_ENTRIES) removeFirst()`. This calls `removeFirst()` which deletes the head node (O(1) — just advance head and fix prev pointer). The log stays capped at MAX_LOG_ENTRIES = 500 entries.

**Q15. Why not use std::list instead of a manual DLL?**
`std::list` is a DLL internally. Using a manual implementation demonstrates the concept clearly for academic evaluation — the examiner can see the `LogNode` struct with `prev` and `next` pointers, and the pointer manipulation in insert/delete. It's easier to explain in a viva.

**Q16. What is the difference between traverseForward() and traverseBackward()?**
`traverseForward()`: Starts at `head_`, follows `next` pointers → head to tail → oldest to newest. O(L).
`traverseBackward()`: Starts at `tail_`, follows `prev` pointers → tail to head → newest to oldest. O(L).
Both are O(L) in time but backward traversal is only possible because every node has a `prev` pointer.

---

## SECTION 3: QUEUE (Access Pipeline)

**Q17. What is a Queue? Why is FIFO important for memory requests?**
A Queue is a linear data structure where insertions happen at the REAR and removals happen at the FRONT — First In, First Out. For memory requests, FIFO guarantees fairness: the first request made is the first served. Without FIFO, later requests could be processed before earlier ones, causing starvation and violating sequential consistency.

**Q18. What are the time complexities of queue operations?**
- `push()` (enqueue): O(1) — insert at rear
- `pop()` (dequeue): O(1) — remove from front
- `front()` (peek): O(1) — read front without removing
- `size()`: O(1)
All O(1) because `std::queue` uses a `std::deque` internally.

**Q19. How did you display the queue contents without destroying it?**
`std::queue` does not support iteration. I created a copy: `std::queue<AccessRequest> copy = pipeline_`. Then I iterated by calling `copy.front()` and `copy.pop()` repeatedly. The original `pipeline_` is unchanged. This is O(R) time and O(R) extra space where R = queue size.

**Q20. What is the difference between a Queue and a Stack?**
- Queue: FIFO. Front for removal, rear for insertion. Used for: request scheduling, BFS, buffers.
- Stack: LIFO. Top for both insertion and removal. Used for: function calls, undo operations, DFS, expression evaluation.
For memory requests, a stack would process the most recent request first — violating fairness.

**Q21. What happens when the pipeline is full and a new request arrives?**
`enqueue()` checks `if (pipeline_.size() >= maxCapacity_)`. If full, it prints an error and returns `false`. The request is not added. This prevents unbounded memory growth and models real hardware buffers that have fixed capacity.

**Q22. How does your pipeline model a real CPU memory controller?**
Real CPUs have **load/store queues** — fixed-size hardware FIFOs that hold pending memory operations. They process in order to maintain memory consistency models (sequential consistency, TSO). My `AccessPipeline` with its FIFO queue and capacity limit directly models this hardware structure.

---

## SECTION 4: HEAP SORT (Page Sorter)

**Q23. What is a heap? What is the heap property?**
A heap is a complete binary tree stored as an array where:
- **Max-heap**: Every parent ≥ its children. Root = maximum element.
- **Min-heap**: Every parent ≤ its children. Root = minimum element.
For array index `i`: left child = `2i+1`, right child = `2i+2`, parent = `(i-1)/2`.

**Q24. Explain the heapify() function.**
`heapify(arr, n, i)` assumes the subtrees rooted at `2i+1` and `2i+2` already satisfy the max-heap property, but `arr[i]` might not. It finds the largest among `arr[i]`, `arr[2i+1]`, `arr[2i+2]`. If `arr[i]` is not largest, it swaps `arr[i]` with the largest child and recursively calls `heapify` on that subtree. Time: O(log n).

**Q25. What is Floyd's algorithm for building a heap? Why is it O(n) not O(n log n)?**
Floyd's algorithm calls `heapify` on every non-leaf node from index `n/2-1` down to `0`. Intuitively, O(n log n) seems right — `n` calls × O(log n) each. But most nodes are near the leaves and their subtrees are small. The mathematical sum converges to O(n). Only O(log n) nodes are near the root.

**Q26. Trace heap sort on [15, 8, 22, 3, 11].**
Build max-heap: `heapify` from index 1 → [22, 11, 15, 3, 8]
Step 1: Swap arr[0]=22 with arr[4]=8 → [8, 11, 15, 3, 22]. Heapify size=4 → [15, 11, 8, 3 | 22]
Step 2: Swap arr[0]=15 with arr[3]=3 → [3, 11, 8, 15 | 22]. Heapify → [11, 3, 8 | 15, 22]
Step 3: Swap arr[0]=11 with arr[2]=8 → [8, 3, 11 | 15, 22]. Heapify → [8, 3 | 11, 15, 22]
Step 4: Swap → [3, 8 | 11, 15, 22]. Final sorted: [3, 8, 11, 15, 22]. ✓

**Q27. Why is heap sort preferred over quicksort for eviction candidates?**
- Quicksort: O(n log n) average but O(n²) worst case (already sorted input).
- Heap sort: O(n log n) **guaranteed** in all cases. O(1) extra space.
For cache management, predictable worst-case performance matters. We can't afford an O(n²) spike during eviction. Heap sort never degrades.

**Q28. What is the space complexity of heap sort?**
O(1) extra space (in-place). The heap is built within the input array — no additional arrays needed. This is important for memory-constrained systems like embedded cache controllers.

**Q29. How did you get top-K eviction candidates efficiently?**
Using a **min-heap** (priority_queue with `std::greater<>`). Insert all pages with their frequency as key. Extract the minimum K times. Each extraction is O(log n). Total: O(n) to build + O(K log n) for K extractions = O(n + K log n). Much better than sorting all n pages when K << n.

**Q30. What is the difference between a heap and a sorted array?**
A sorted array supports O(1) min/max but O(n) insert. A heap supports O(log n) insert AND O(log n) extract-min/max. For streaming eviction decisions (new pages arrive, old ones get evicted), a heap is far more efficient than maintaining a sorted array.

---

## SECTION 5: GRAPH (Cluster Infrastructure)

**Q31. What is a graph? Define vertices and edges in your system.**
A graph G = (V, E) consists of vertices (nodes) connected by edges. In CacheSync:
- **Vertices**: Cluster machines (each with a serial ID and node index)
- **Edges**: Network links between machines, weighted by latency (ms) and bandwidth (Mbps)

**Q32. What is the difference between an adjacency list and an adjacency matrix?**
- **Adjacency Matrix**: V×V array. Space O(V²). Edge check O(1). Neighbor iteration O(V).
- **Adjacency List**: Array of lists. Space O(V+E). Edge check O(degree). Neighbor iteration O(degree).
For sparse graphs (most nodes connect to few others), adjacency list is far more memory-efficient. A 64-node cluster with ~3 edges/node: matrix needs 64×64=4096 entries; list needs 64 + 192 = 256 entries.

**Q33. Why is the cluster network modeled as an undirected graph?**
Network links between machines are bidirectional — if A can send to B, B can send to A on the same physical wire. I set `directed_ = false`, and `addEdge()` adds edges in both directions. A directed graph would only model one-way links (applicable for asymmetric links, not standard Ethernet).

**Q34. What are the edge weights in your graph?**
Each `Edge` struct stores:
- `latency` (ms) — transmission time, used as Dijkstra's weight
- `bandwidth` (Mbps) — capacity of the link, informational
- `neighbor` — destination node index

**Q35. What is the degree of a node?**
The degree of node `v` is the number of edges incident to it. In code: `adjList_[v].size()`. In our cluster of 5 nodes with 7 undirected edges, the average degree is 2×7/5 = 2.8 edges per node.

**Q36. How do you remove a node from your graph?**
`removeNode(i)` clears `adjList_[i]` and marks `nodeLabels_[i] = "[REMOVED]"`. It also iterates all other nodes' adjacency lists and removes any edge pointing to `i`. This is O(V + E) — O(V) for the outer loop, O(degree) for inner removal. Node indices remain stable (no shifting).

**Q37. What is a connected graph? Is your cluster graph always connected?**
A graph is connected if there is a path between every pair of nodes. The cluster graph should be connected so every machine can communicate with every other. If a machine goes offline (node removed), the graph might become disconnected — Dijkstra would return `INF_LATENCY` for unreachable nodes, which we surface as "UNREACHABLE" in the UI.

---

## SECTION 6: DIJKSTRA'S ALGORITHM (Coherence Channel)

**Q38. What problem does Dijkstra's algorithm solve?**
Single Source Shortest Path (SSSP): Given a weighted graph and a source node, find the minimum-cost path from the source to every other node. In CacheSync, "cost" = network latency. We find the minimum-latency route for routing coherence messages.

**Q39. Explain Dijkstra's algorithm step by step.**
1. Initialize `dist[src] = 0`, all others = ∞. Push `(0, src)` to min-heap.
2. While heap is not empty:
   a. Extract `(d, u)` — the node with minimum current distance.
   b. If `d > dist[u]`: skip (stale entry).
   c. For each neighbor `v` of `u` with edge weight `w`:
      - If `dist[u] + w < dist[v]`: **relax** — update `dist[v]`, set `parent[v] = u`, push `(dist[v], v)`.
3. Reconstruct path using `parent[]` array.

**Q40. What is relaxation in Dijkstra?**
Relaxation is the core operation: checking if a shorter path to node `v` exists via node `u`. If `dist[u] + weight(u,v) < dist[v]`, we "relax" the edge — update `dist[v]` to the shorter distance and record `parent[v] = u` for path reconstruction. This is the greedy improvement step.

**Q41. Why does Dijkstra fail with negative edge weights?**
Dijkstra's greedy assumption is: once a node is extracted from the heap with distance `d`, `d` is the true shortest distance. With negative weights, a path through a later node could reduce the distance of an already-finalized node — violating this assumption. The algorithm would miss the true shortest path. Use Bellman-Ford for negative weights.

**Q42. What is the time complexity of Dijkstra with a binary heap?**
O((V + E) log V). Each node is extracted from the heap once: O(V log V). Each edge is processed (potentially inserting to heap) once: O(E log V). Total: O((V + E) log V). For our 5-node cluster: O(5 × 7 × log 5) ≈ O(81) — essentially instantaneous.

**Q43. How do you reconstruct the shortest path from the parent array?**
Walk backward from destination: `path = []; v = dst; while v != -1: path.append(v); v = parent[v]`. Stop when `v == src` (parent[src] = -1). Reverse the path. The result is the node sequence from src to dst. Time: O(V) in the worst case (path traverses all nodes).

**Q44. What data structure did you use for the min-heap in Dijkstra?**
`std::priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>>`. The `greater<>` comparator makes it a **min-heap** — smallest element (shortest distance) is at the top. By default, `priority_queue` is a max-heap, which would give longest path.

**Q45. Why do you skip stale entries in the heap?**
When a node's distance is updated, we push the new `(dist, node)` to the heap. The old entry `(old_dist, node)` remains. When the old entry is extracted, `old_dist > dist[node]` (the node was already processed with a shorter distance). We skip it to avoid processing a node multiple times with incorrect distances.

**Q46. Compare Dijkstra vs Bellman-Ford vs Floyd-Warshall for this project.**
- Dijkstra: O((V+E) log V). Non-negative weights only. SSSP. ✓ **Best for this project.**
- Bellman-Ford: O(VE). Handles negative weights. Slower. Not needed here.
- Floyd-Warshall: O(V³). All-pairs shortest path. Overkill for our 5-10 node cluster. Good for pre-computing a routing table.

**Q47. What is the broadcast invalidation scenario and how does Dijkstra help?**
When machine M writes to block B, all other machines caching B must be invalidated. For each sharer, we run Dijkstra from M's node to find the minimum-latency route. The invalidation message travels this route. This minimizes the time before all caches are consistent, reducing the "stale data window."

---

## SECTION 7: BINARY SEARCH TREE (Alignment Controller)

**Q48. What is a Binary Search Tree (BST)?**
A BST is a binary tree where every node satisfies: all nodes in the **left subtree** have keys < node's key, and all nodes in the **right subtree** have keys > node's key. This property enables O(log n) search, insert, and delete for balanced trees.

**Q49. What does std::map use internally? Why is it O(log n)?**
`std::map` uses a **Red-Black Tree** — a self-balancing BST. After every insertion/deletion, it applies rotation and recoloring rules to keep the tree height O(log n). This guarantees O(log n) operations even for adversarial insertion order (e.g., sorted keys), unlike a naive BST which can degrade to O(n).

**Q50. Why did you use std::map (BST) for the Alignment Controller instead of unordered_map?**
Storage partitions are accessed by address ranges. Three operations require sorted order:
1. `rangeQuery(lo, hi)` — find all partitions with start addresses in [lo, hi]. Needs sorted keys.
2. `findNearestAligned(addr)` — find the smallest start address ≥ addr. Needs sorted keys.
3. `inorderTraversal()` — display partitions in address order. Needs sorted keys.
`unordered_map` cannot support any of these in better than O(n). `std::map` supports all three in O(log n + K).

**Q51. What is lower_bound() and why is it a key BST operation?**
`lower_bound(k)` returns an iterator to the first key ≥ `k` in the sorted map. Time: O(log n). It works by doing a BST search that goes left when the key is too large and right when too small, landing at the leftmost key that satisfies ≥ k. This enables `findNearestAligned()` — find the next partition boundary at or above a given address.

**Q52. What is inorder traversal of a BST?**
Visit left subtree → Visit root → Visit right subtree. For a BST, inorder traversal produces keys in **ascending sorted order**. In `std::map`, iterating with a range-based for loop performs inorder traversal automatically (the map maintains this invariant). Time: O(n).

**Q53. How does your range query work?**
```cpp
auto start = bst_.lower_bound(lo);  // first key >= lo
auto end   = bst_.upper_bound(hi);  // first key > hi
for (auto it = start; it != end; ++it) { results.push_back(it->second); }
```
`lower_bound` and `upper_bound` are each O(log n). The iteration is O(K) where K = number of results. Total: O(log n + K). With an unordered_map, you'd have to scan all entries: O(n).

**Q54. What is the difference between lower_bound and upper_bound?**
For a sorted set `{1, 3, 5, 7}`:
- `lower_bound(3)` → iterator to `3` (first key ≥ 3)
- `upper_bound(3)` → iterator to `5` (first key > 3)
For range `[lo, hi]`: elements from `lower_bound(lo)` to `upper_bound(hi)` covers all keys in `[lo, hi]` inclusive.

**Q55. How do you detect partition overlap?**
Given a new partition [startAddr, endAddr), I check:
1. The partition just before `startAddr` using `lower_bound(startAddr) - 1`. If its `endAddress > startAddr`, there's overlap.
2. The partition at or after `startAddr`. If its `startAddress < endAddr`, there's overlap.
This covers both "new partition extends into existing one" and "existing partition extends into new one".

---

## SECTION 8: COMPLEXITY ANALYSIS

**Q56. What is Big-O notation?**
Big-O notation describes the **upper bound** on the growth rate of an algorithm's resource usage (time or space) as input size grows toward infinity. O(f(n)) means the algorithm takes at most c×f(n) operations for large n, for some constant c. It ignores constants and lower-order terms.

**Q57. What is the difference between O(1), O(log n), O(n), O(n log n), and O(n²)?**
For n = 1000:
- O(1) = 1 operation
- O(log n) ≈ 10 operations
- O(n) = 1000 operations
- O(n log n) ≈ 10,000 operations
- O(n²) = 1,000,000 operations
This explains why O(1) hash lookup beats O(n) linear scan at scale.

**Q58. What is the total time complexity of processing one WRITE request?**
1. `registry_.getMachine()` → O(1)
2. `directory_.lookupBlock()` → O(1)
3. `broadcastInvalidate()` → O(S × (V+E) log V) where S = sharer count
4. `directory_.invalidateBlock()` → O(S) to clear sharer set
5. `directory_.updateBlockState()` → O(1)
6. `log_.appendLog()` → O(1)
**Total: O(S × (V+E) log V)** — dominated by Dijkstra broadcast.

**Q59. What is amortized complexity?**
Amortized complexity averages the cost over a sequence of operations. Hash table insertion is O(1) amortized — most inserts are O(1), but occasional rehash is O(n). Averaged over n operations, each costs O(1). Similarly, heap sort's `buildMaxHeap` is O(n) amortized — most heapify calls are on small subtrees.

**Q60. Why is heap sort O(n log n) while building the heap is O(n)?**
Building the heap (Floyd's): Most nodes are at low levels of the tree with short sift-down paths. The sum Σ(height at level i × nodes at level i) converges to O(n). Extraction phase: n-1 extractions × O(log n) heapify each = O(n log n). Building is a one-time cost; extraction is the bottleneck.

---

## SECTION 9: OOP CONCEPTS

**Q61. What OOP principles did you use in CacheSync?**
1. **Encapsulation**: Each module is a class with private data and public methods. `directory_` members are private; only exposed through controlled methods.
2. **Abstraction**: `CoherenceChannel` hides Dijkstra implementation details. Users call `findShortestPath()` without knowing about min-heaps.
3. **Modularity**: 8 separate classes, each in its own header/source file. One class = one responsibility.
4. **Composition**: `CacheSyncController` owns instances of all 8 modules.

**Q62. What is the difference between composition and inheritance?**
- **Composition**: "has-a" relationship. `CacheSyncController` has a `DistributionDirectory`. If the controller is destroyed, the directory is destroyed.
- **Inheritance**: "is-a" relationship. A `SortedDirectory` might inherit from `DistributionDirectory` and add ordering.
I used composition because the controller orchestrates independent modules — they don't share behavior via inheritance.

**Q63. Why did you delete the copy constructor of CacheSyncController?**
`CacheSyncController` holds a raw pointer `CoherenceChannel* channel_` and `Analytics* analytics_`. If the controller were copied, both the original and copy would point to the same objects. When one is destroyed, `delete channel_` would be called — the other copy now holds a dangling pointer. Deleting copy/move prevents this double-free bug.

**Q64. What is RAII and how is it used in your project?**
RAII (Resource Acquisition Is Initialization): resources are acquired in constructors and released in destructors. `HistoryLog::~HistoryLog()` walks the DLL and `delete`s every node. `CacheSyncController::~CacheSyncController()` `delete`s `channel_` and `analytics_`. Resources are always released, even if exceptions occur.

**Q65. What is a struct vs a class in C++?**
The only difference is default access: `struct` members are `public` by default; `class` members are `private`. I used `struct` for data models (`CacheBlock`, `LogEntry`, `Edge`) because they are plain data containers with no invariants to protect. I used `class` for modules (`DistributionDirectory`, etc.) because they have private state and controlled access.

---

## SECTION 10: REAL-WORLD CACHE COHERENCE

**Q66. What is cache coherence? Why is it a problem in multi-processor systems?**
In multi-processor systems, each CPU has its own cache. When CPU A writes to address X, CPU B's cached copy of X becomes stale. Cache coherence ensures all processors see a consistent view of shared memory. Without it, a program might read old data from cache, causing incorrect behavior.

**Q67. What is the MESI protocol?**
MESI is a 4-state cache coherence protocol:
- **M (Modified)**: Only this cache has the line, it has been written (dirty).
- **E (Exclusive)**: Only this cache has the line, it is clean.
- **S (Shared)**: Multiple caches have the line, all clean.
- **I (Invalid)**: Cache line is not valid.
My `PageState` enum mirrors MESI exactly (MODIFIED, EXCLUSIVE, SHARED, INVALID).

**Q68. What is a directory-based coherence protocol?**
Instead of broadcasting every coherence message to all processors (snooping), a **directory** tracks which processors cache each memory block. When a write occurs, the directory sends invalidations only to the sharers — not everyone. This scales better in large clusters. My `DistributionDirectory` with its `sharers` set implements this exactly.

**Q69. How does your system compare to Intel's QPI (QuickPath Interconnect)?**
Intel QPI connects processors via point-to-point links with measured latencies. My `ClusterGraph` models this topology — weighted edges represent QPI link latencies. Dijkstra finds the minimum-latency route, mirroring how QPI routing tables are computed. The CoherenceChannel broadcasting invalidations mirrors QPI's coherence message routing.

**Q70. What is NUMA (Non-Uniform Memory Access)?**
In NUMA systems, each processor has local memory (fast access) and remote memory (accessed via interconnect — slower). Memory access time depends on which processor made the request. My `ClusterGraph` with latency weights models NUMA's non-uniform access — a message from node A to node B may take 10ms, while A to C takes 50ms.

---

## SECTION 11: DESIGN DECISIONS

**Q71. Why is the CacheSyncController a separate class from the modules?**
Single Responsibility Principle. Each module (Directory, Log, Pipeline, etc.) does one thing well. The controller orchestrates them — it knows the coherence protocol sequence but doesn't implement the DSA internals. This separation makes modules independently testable and replaceable.

**Q72. Why did you store CoherenceChannel as a raw pointer?**
`CoherenceChannel` holds a **reference** to `ClusterGraph`. References must be initialized in the constructor initializer list and cannot be reseated. But `CoherenceChannel` needs to be reconstructed after the graph is populated (in `loadSampleData`). A raw pointer allows `delete channel_; channel_ = new CoherenceChannel(graph_)`. A `unique_ptr` would also work.

**Q73. Why does the graph node index stay stable after removal?**
Removing a node by marking its label `"[REMOVED]"` keeps all existing edge references valid — they use integer indices. If we shifted all indices after removal, every edge in every adjacency list would need updating: O(V + E). The stable-index approach is O(V + E) for the one-time removal but O(1) for all subsequent operations.

**Q74. Why did you use verbose mode for Heap Sort?**
The viva examiner expects to see the algorithm working step-by-step. Verbose mode prints the heap array after each heapify call, showing the progression from unsorted array → max-heap → sorted array. This is the academic value of the demonstration.

**Q75. What would you change to make CacheSync production-grade?**
1. Thread safety: `std::mutex` on all shared data structures
2. Network sockets: actual inter-machine communication
3. Persistent B-Tree: replace `std::map` with a disk-backed B-Tree for alignment
4. Distributed directory: partition the directory across machines (consistent hashing)
5. Hardware timestamps: use `std::chrono::high_resolution_clock` for microsecond precision

---

## SECTION 12: TRICKY / EXTERNAL EXAMINER QUESTIONS

**Q76. Can hash table operations ever be O(n)? When?**
Yes. In the worst case, all keys hash to the same bucket. The chain becomes a linked list of length n. Every operation must traverse the entire chain: O(n). This is called a "hash flood attack" when adversarial inputs are crafted to collide intentionally. Production systems use **random universal hashing** to prevent this.

**Q77. What is the difference between heapSort and using a priority_queue directly?**
Heap sort operates **in-place** on an array — O(1) extra space. `priority_queue` allocates a separate internal vector — O(n) extra space. For top-K operations, `priority_queue` is more convenient. For sorting a large array with no extra memory budget, heap sort is better.

**Q78. If you were to add BFS to find the number of hops (unweighted), would it conflict with Dijkstra?**
No conflict. BFS on the graph (ignoring weights) finds the minimum number of hops. Dijkstra on the same graph (using weights) finds the minimum latency. Both give "shortest path" but by different metrics. BFS is O(V+E); Dijkstra is O((V+E) log V). For hop count, BFS is strictly faster.

**Q79. What is the danger of the invalidate-before-update sequence in your WRITE protocol?**
There is a brief window between invalidating sharers and marking the block as MODIFIED in the directory. If another READ request is processed in that window, it sees `INVALID` state and may trigger an unnecessary fetch. In real systems, this window is protected by an **atomic directory transaction** or **lock-based serialization**.

**Q80. Your DLL searchByBlock is O(L). How would you make it O(1)?**
Maintain a secondary hash map: `unordered_map<int, vector<LogNode*>> blockIndex_` mapping block ID to all log nodes for that block. On append, also insert into the index. Then `searchByBlock(id)` is O(1) lookup in the hash + O(K) to print K results. Trade-off: O(L) extra space for the index.

**Q81. What happens if Dijkstra is called on a graph with an isolated node?**
`dist[isolatedNode]` remains `INF_LATENCY` — the node is never relaxed (no edges to reach it). `result.reachable = false`. My code handles this explicitly, printing "UNREACHABLE" in the display. This correctly models a machine that has gone offline.

**Q82. In your BST, what happens if you insert keys in sorted order (1, 2, 3, 4, 5)?**
For a naive BST, sorted insertion produces a degenerate tree (linked list) with O(n) operations. `std::map` uses a **Red-Black Tree** which self-balances after each insertion. No matter the insertion order, the height stays O(log n), guaranteeing O(log n) operations. This is why I chose `std::map` over a manual BST.

**Q83. What is the memory layout of std::queue?**
`std::queue` is a container adaptor — it wraps `std::deque` by default. A `deque` (double-ended queue) allocates memory in fixed-size **chunks** connected by a pointer array. This allows O(1) push_back and pop_front without shifting elements. The deque chunks are not contiguous like a vector.

**Q84. If two machines request a WRITE to the same block simultaneously, what happens?**
In the current system, requests are queued in the FIFO pipeline. One request will be dequeued first, run the full WRITE protocol (invalidate all sharers, take exclusive ownership), and mark the block as MODIFIED. When the second request is dequeued, it finds the block in MODIFIED state owned by the first machine — it must first request the data from the first machine's cache via CoherenceChannel, then repeat the invalidation cycle.

**Q85. Can your project handle cycles in the graph for Dijkstra?**
Yes. Dijkstra handles cycles because of the "stale entry" check: `if (d > dist[u]) continue`. If node u is in a cycle and gets re-added to the heap with a longer distance, the stale check skips it. The algorithm terminates because each edge relaxation strictly decreases some `dist[v]`, bounded below by 0.

---

## SECTION 13: EXPECTED FACULTY QUESTIONS

**Q86. Which module took the most effort to implement and why?**
CoherenceChannel + ClusterGraph together were the most effort. Dijkstra requires careful min-heap management, correct relaxation, and accurate path reconstruction. The graph module needed to provide a stable interface (getNeighbors, getLabel, getNodeIndex) that both the controller and Dijkstra depend on. Getting the cross-module interaction correct required careful design.

**Q87. How did you test your project?**
I tested each module independently: loaded sample data, verified display outputs, tested edge cases (empty graph, single node, direct path, no path). The simulation mode tests the integrated system by generating random events. I also tested persistence by saving and reloading all data.

**Q88. What is the role of the Analytics Dashboard?**
It aggregates statistics from all 8 modules — total blocks, nodes, requests, log entries, most active block, pipeline utilization, log utilization — into a single professional display with health bars. In a real system, this would be the operations monitoring screen. For the viva, it demonstrates that all modules are integrated and working together.

**Q89. What file format did you use for persistence and why?**
Pipe-delimited plain text (e.g., `101|SN-A1001|2|1|15|4096`). Each line is one record; fields separated by `|` (avoiding commas which might appear in machine names). Loading uses `std::istringstream` with `getline(ss, token, '|')` for each field. This is simple to implement, human-readable, and debuggable without special tools.

**Q90. How would you add a new DSA module to the system?**
1. Create `include/newmodule/NewModule.h` and `src/newmodule/NewModule.cpp`
2. Add the module as a member of `CacheSyncController`
3. Add a getter `getNewModule()` in the controller
4. Add persistence calls in `saveAll()` / `loadAll()`
5. Add a menu entry in `main.cpp`
6. Update `CMakeLists.txt` if needed
The modular architecture makes this straightforward.

**Q91. What would happen if the data directory doesn't exist when you try to save?**
`std::ofstream f(filename)` would fail to open if the directory doesn't exist. The `if (!f.is_open())` check catches this and prints an error. The save operation returns `false`. The CMakeLists.txt creates the `data/` directory at build time using `file(MAKE_DIRECTORY)`.

**Q92. How does the simulation mode work?**
`runSimulation(steps)` generates `steps` random events: randomly picks a machine and a block, then randomly performs one of: enqueue READ, enqueue WRITE, increment block access frequency, or process next pipeline request. This demonstrates all DSA operations running together under load.

**Q93. What is the Global Search feature?**
It accepts any string query, tries to interpret it as an integer (block ID), and if so, searches the directory and history log for that block. It also searches the machine registry for the string as a serial ID, and the history log for machine-related entries. One search box, multiple modules queried — enterprise UX pattern.

**Q94. How did you ensure no memory leaks in the DLL?**
`HistoryLog::~HistoryLog()` walks from `head_` to the end via `next` pointers and `delete`s every node. Every `new LogNode(...)` in `appendLog()` is matched by a `delete` in either the destructor, `removeFirst()`, `removeLast()`, or `removeById()`. No node is ever abandoned without being deleted.

**Q95. What C++17 features did you use?**
1. Structured bindings: `auto [d, u] = minHeap.top()` (instead of `.first/.second`)
2. `auto` type deduction in range-for: `for (const auto& [id, blk] : directory_)`
3. `std::string_view` could be used for const string params (optimization)
4. Guaranteed copy elision (implicit) in return statements

---

## SECTION 14: EASY WARM-UP QUESTIONS

**Q96. What is the name of your project and what problem does it solve?**
CacheSync – Distributed Memory Directory Cluster Core. It simulates a distributed shared memory system where multiple machines share cache blocks. It solves: slow block lookup (Hash Table), no history tracking (DLL), unordered requests (Queue), slow machine ID (Hash Table), unranked pages (Heap Sort), no topology model (Graph), no route calculation (Dijkstra), and inefficient alignment (BST).

**Q97. How many DSA modules does CacheSync have? Name them.**
8 modules:
1. Distribution Directory – Hash Table
2. History Log – Doubly Linked List
3. Access Pipeline – Queue
4. Machine Registry – Hash Table
5. Page Sorter – Heap Sort
6. Clustering Infrastructure – Graph
7. Coherence Channel – Dijkstra
8. Alignment Controller – Binary Search Tree

**Q98. What programming language and standard did you use?**
C++ with the C++17 standard. Key C++17 features used: structured bindings, `std::string_view`, guaranteed copy elision, `if constexpr`, and `auto` in range-for with structured bindings.

**Q99. What is the role of the CacheSyncController?**
It is the central orchestrator. It owns instances of all 8 modules, implements the cache coherence protocol (handling READ/WRITE/INVALIDATE/EVICT requests by coordinating between modules), and exposes the high-level simulation, search, and persistence interfaces. It does not implement any DSA itself — it uses the DSA modules.

**Q100. What is the most important thing you learned building this project?**
Each Data Structure solves a specific problem constraint. Hash Table for O(1) lookup, DLL for O(1) bidirectional traversal, Queue for fairness, Heap for in-place sorting, Graph for topology, Dijkstra for optimal routing, BST for ordered range queries. No single data structure is universally best — the access patterns and constraints of the problem dictate the choice. This is the fundamental insight of DSA.

---

*End of Viva Q&A – CacheSync DSA Project*
*Prepared for B.Tech CSE DSA Using C++ Examination*
