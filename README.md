# 🚀 CacheSync - Distributed Memory Directory Cluster Core

A console-based simulation of a **Distributed Memory Management System** implemented entirely in **C++** using **Data Structures and Algorithms (DSA)**. The project demonstrates how distributed systems maintain cache coherence, process memory requests, manage network topology, and optimize storage organization.

---

## 📚 Course Information

**Course:** Data Structures & Algorithms Using C++ (DSA-I)
**Program:** B.Tech Computer Science and Engineering (CSE)
**University:** ITM Skills University
**Semester:** II
**Academic Year:** 2025-29

---

## 👨‍💻 Developed By

**Name:** Lakshya Purohit
**Program:** B.Tech CSE
**University:** ITM Skills University

---

# 📖 Problem Statement

CacheSync is a distributed computing system where multiple host machines share memory resources and must keep their cache directories consistent.

The system faces several challenges:

* Slow cache block lookup and mapping
* No history tracking of coherence operations
* Unordered read/write request processing
* Slow host node identification
* No page prioritization mechanism
* No cluster topology representation
* Inability to determine the shortest communication path
* Inefficient storage partition management

The objective is to design and implement an efficient distributed memory simulator using Data Structures and Algorithms in C++.

---

# 🎯 Project Objectives

* Implement fast cache block mapping.
* Track memory coherence history.
* Process requests fairly and sequentially.
* Enable quick machine identification.
* Prioritize frequently updated pages.
* Represent cluster topology efficiently.
* Determine the shortest communication path.
* Manage storage partitions effectively.
* Demonstrate real-world applications of Data Structures and Algorithms.

---

# 🏗️ System Architecture

```text
                    CacheSync System
                           |
        ------------------------------------------------
        |              |               |              |
  Distribution      Access         Cluster        Alignment
    Directory       Pipeline     Infrastructure   Controller
        |              |               |              |
   History Log   Machine Registry  Dijkstra Path   BST Storage
```

---

# ⚡ Data Structures & Algorithms Used

| Module                    | Data Structure / Algorithm   | Purpose                        | Complexity     |
| ------------------------- | ---------------------------- | ------------------------------ | -------------- |
| Distribution Directory    | Hash Table (`unordered_map`) | Fast cache lookup              | O(1)           |
| History Log               | Doubly Linked List           | Forward and backward traversal | O(1) insertion |
| Access Pipeline           | Queue                        | FIFO request processing        | O(1)           |
| Machine Registry          | Hash Table (`unordered_map`) | Instant machine lookup         | O(1)           |
| Page Sorter               | Heap Sort                    | Page prioritization            | O(n log n)     |
| Clustering Infrastructure | Graph (Adjacency List)       | Network representation         | O(V + E)       |
| Coherence Channel         | Dijkstra's Algorithm         | Shortest path calculation      | O((V+E) log V) |
| Alignment Controller      | Binary Search Tree (BST)     | Partition management           | O(log n)       |

---

# 🧩 Features

### 📁 Distribution Directory

* Add Cache Block
* Search Cache Block
* Update Cache Block
* Delete Cache Block
* Display Directory

### 📝 History Log

* Record Cache Operations
* Forward Traversal
* Backward Traversal
* Error Investigation

### 🔄 Access Pipeline

* Add Memory Requests
* Process Requests
* Display Pending Requests

### 🖥️ Machine Registry

* Register Machines
* Search Machine Details
* Display Machine Information

### 📊 Page Sorter

* Add Pages
* Sort by Update Frequency
* Display Priority Ranking

### 🌐 Cluster Infrastructure

* Add Cluster Nodes
* Add Network Connections
* Display Network Topology

### ⚡ Coherence Channel

* Find Shortest Path
* Calculate Transmission Cost
* Display Route

### 💾 Alignment Controller

* Insert Partitions
* Search Partitions
* Delete Partitions
* Display Sorted Partitions

---

# 📂 Project Structure

```text
CacheSync/
│
├── include/
│   ├── DistributionDirectory.h
│   ├── HistoryLog.h
│   ├── AccessPipeline.h
│   ├── MachineRegistry.h
│   ├── PageSorter.h
│   ├── ClusterGraph.h
│   ├── CoherenceChannel.h
│   └── AlignmentController.h
│
├── src/
│   ├── main.cpp
│   ├── DistributionDirectory.cpp
│   ├── HistoryLog.cpp
│   ├── AccessPipeline.cpp
│   ├── MachineRegistry.cpp
│   ├── PageSorter.cpp
│   ├── ClusterGraph.cpp
│   ├── CoherenceChannel.cpp
│   └── AlignmentController.cpp
│
├── docs/
├── screenshots/
├── sample_outputs/
├── data/
├── README.md
└── CMakeLists.txt
```

---

# 🔄 Project Workflow

```text
Register Machines
        ↓
Store Cache Blocks
        ↓
Receive Read/Write Requests
        ↓
Process Requests using Queue
        ↓
Record History Logs
        ↓
Sort Frequently Updated Pages
        ↓
Represent Cluster Network
        ↓
Find Shortest Transmission Path
        ↓
Manage Storage Partitions
        ↓
Generate Analytics
```

---

# 💻 Sample Output

```text
=========== CACHESYNC ===========
1. Distribution Directory
2. History Log
3. Access Pipeline
4. Machine Registry
5. Page Sorter
6. Cluster Infrastructure
7. Coherence Channel
8. Alignment Controller
9. Analytics Dashboard
0. Exit
=================================
```

---

# 📈 Complexity Analysis

| Operation          | Complexity     |
| ------------------ | -------------- |
| Cache Block Search | O(1)           |
| Machine Search     | O(1)           |
| Queue Operations   | O(1)           |
| Log Traversal      | O(n)           |
| Heap Sort          | O(n log n)     |
| Dijkstra Algorithm | O((V+E) log V) |
| BST Operations     | O(log n)       |

---

# 🚀 Compilation & Execution

### Clone Repository

```bash
git clone https://github.com/TARGETnotFOUNDhere/CacheSync.git
cd CacheSync
```

### Compile

```bash
g++ -std=c++17 src/*.cpp -o CacheSync
```

### Run

```bash
./CacheSync
```

---

# 📸 Screenshots

Add screenshots here:

* Main Menu
* Distribution Directory Operations
* History Log
* Queue Processing
* Heap Sort Output
* Graph Representation
* Dijkstra Shortest Path
* BST Traversal
* Analytics Dashboard

---

# 📊 Results & Observations

* Achieved constant-time lookup using Hash Tables.
* Maintained request fairness using Queue.
* Enabled operation tracing using Doubly Linked List.
* Efficiently represented cluster topology using Graphs.
* Determined shortest communication routes using Dijkstra's Algorithm.
* Prioritized active pages using Heap Sort.
* Organized storage partitions using BST.

---

# 🔮 Future Scope

* Multi-threaded request processing
* LRU and LFU cache replacement policies
* Failure recovery mechanisms
* GUI-based simulation
* Database integration
* Real-time distributed network simulation

---

# 🏆 Conclusion

CacheSync successfully demonstrates the practical application of Data Structures and Algorithms in distributed computing systems. The project integrates Hash Tables, Doubly Linked Lists, Queues, Heap Sort, Graphs, Dijkstra's Algorithm, and Binary Search Trees to build an efficient distributed memory management simulator entirely in C++.

---

## ⭐ If you found this project useful, consider giving it a star!
