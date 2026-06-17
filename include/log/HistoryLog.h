/*
 * =============================================================================
 * FILE        : HistoryLog.h
 * MODULE      : History Log
 * DSA USED    : Doubly Linked List (manual implementation)
 * PURPOSE     : Maintains a full sequential audit trail of every coherence
 *               operation — readable forward and backward.
 *
 * WHY DOUBLY LINKED LIST:
 *   - Append (tail insert) is O(1) — every operation appends a log entry.
 *   - Backward traversal is O(1) per step → needed for rollback investigation.
 *   - Arbitrary deletion (log pruning) is O(1) with node pointer.
 *   - std::list would work, but manual DLL demonstrates the DSA concept clearly.
 *
 * COMPLEXITY:
 *   - appendLog()        → O(1)
 *   - traverseForward()  → O(L)
 *   - traverseBackward() → O(L)
 *   - searchByBlock()    → O(L)
 *   - pruneOldEntries()  → O(L)
 *   L = number of log entries
 * =============================================================================
 */

#pragma once
#ifndef HISTORY_LOG_H
#define HISTORY_LOG_H

#include "../common/types.h"
#include "../common/utils.h"
#include <string>
#include <iostream>
#include <vector>

namespace CacheSync {

// ─────────────────────────────────────────────────────────────────────────────
// DATA MODEL: LogEntry
// ─────────────────────────────────────────────────────────────────────────────
    struct LogEntry {
        int         logId;
        OpType      operation;
        std::string machineId;
        int         blockId;
        std::string oldState;
        std::string newState;
        std::string timestamp;
        std::string details;   // Extra context (e.g., "Sharer: M2")

        LogEntry()
            : logId(-1), operation(OpType::READ), blockId(-1) {
            timestamp = getCurrentTimestamp();
        }

        LogEntry(int id, OpType op, const std::string& machine,
                 int block, const std::string& oldS, const std::string& newS,
                 const std::string& detail = "")
            : logId(id), operation(op), machineId(machine), blockId(block),
              oldState(oldS), newState(newS), details(detail) {
            timestamp = getCurrentTimestamp();
        }
    };

// ─────────────────────────────────────────────────────────────────────────────
// DOUBLY LINKED LIST NODE
// ─────────────────────────────────────────────────────────────────────────────
    struct LogNode {
        LogEntry  data;
        LogNode*  prev;
        LogNode*  next;

        explicit LogNode(const LogEntry& entry)
            : data(entry), prev(nullptr), next(nullptr) {}
    };

// ─────────────────────────────────────────────────────────────────────────────
// CLASS: HistoryLog – Manual Doubly Linked List
// ─────────────────────────────────────────────────────────────────────────────
    class HistoryLog {
    private:
        LogNode* head_;          // Front of the list (oldest entry)
        LogNode* tail_;          // Back of the list (newest entry)
        int      size_;
        int      nextLogId_;

    public:
        HistoryLog();
        ~HistoryLog();

        // ── Core DLL Operations ───────────────────────────────────────────────

        /**
         * appendLog – Inserts new entry at TAIL. O(1).
         * Demonstrates: tail insert in Doubly Linked List.
         */
        void appendLog(OpType op, const std::string& machineId,
                       int blockId, const std::string& oldState,
                       const std::string& newState,
                       const std::string& details = "");

        /**
         * removeFirst – Removes HEAD node. O(1).
         * Used for: log pruning (FIFO eviction of oldest entries).
         */
        bool removeFirst();

        /**
         * removeLast – Removes TAIL node. O(1).
         * Demonstrates backward unlinking in DLL.
         */
        bool removeLast();

        /**
         * removeById – Removes a specific log entry by ID. O(L).
         * Demonstrates: arbitrary deletion with pointer maintenance.
         */
        bool removeById(int logId);

        // ── Traversal Operations ──────────────────────────────────────────────

        /**
         * traverseForward – Print from HEAD to TAIL (oldest → newest). O(L).
         */
        void traverseForward()  const;

        /**
         * traverseBackward – Print from TAIL to HEAD (newest → oldest). O(L).
         * KEY DLL ADVANTAGE: possible because every node has prev pointer.
         */
        void traverseBackward() const;

        /**
         * printRecent – Print last N entries (backward traversal). O(N).
         */
        void printRecent(int n) const;

        // ── Search ────────────────────────────────────────────────────────────

        /**
         * searchByBlock – Find all entries for a given block ID. O(L).
         */
        void searchByBlock(int blockId)   const;

        /**
         * searchByMachine – Find all entries for a given machine ID. O(L).
         */
        void searchByMachine(const std::string& machineId) const;

        /**
         * searchByOperation – Find all entries of a given operation. O(L).
         */
        void searchByOperation(OpType op) const;

        // ── Queries ───────────────────────────────────────────────────────────
        int  getSize()     const { return size_; }
        bool isEmpty()     const { return size_ == 0; }
        LogNode* getHead() const { return head_; }
        LogNode* getTail() const { return tail_; }

        // ── Display ───────────────────────────────────────────────────────────
        void display()     const;   // Full forward display
        void displayStats() const;

        // ── Persistence ───────────────────────────────────────────────────────
        bool saveToFile(const std::string& filename)  const;
        bool loadFromFile(const std::string& filename);

    private:
        void printEntry(const LogEntry& e) const;
    };

} // namespace CacheSync

#endif // HISTORY_LOG_H
