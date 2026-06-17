/*
 * =============================================================================
 * FILE        : AccessPipeline.h
 * MODULE      : Access Pipeline
 * DSA USED    : Queue (std::queue – FIFO)
 * PURPOSE     : Process memory access requests in strict arrival order,
 *               guaranteeing fairness and sequential consistency.
 *
 * WHY QUEUE:
 *   - FIFO ensures the first request received is the first processed.
 *   - Models real hardware request buffers in memory controllers exactly.
 *   - O(1) enqueue (push) and dequeue (pop) — zero processing overhead.
 *   - Prevents starvation: no request is skipped while later ones are served.
 *
 * COMPLEXITY:
 *   - enqueue()  → O(1)
 *   - dequeue()  → O(1)
 *   - peek()     → O(1)
 *   - display()  → O(R) where R = queue size
 * =============================================================================
 */

#pragma once
#ifndef ACCESS_PIPELINE_H
#define ACCESS_PIPELINE_H

#include "../common/types.h"
#include "../common/utils.h"
#include <queue>
#include <string>
#include <vector>
#include <iostream>

namespace CacheSync {

// ─────────────────────────────────────────────────────────────────────────────
// DATA MODEL: AccessRequest
// ─────────────────────────────────────────────────────────────────────────────
    struct AccessRequest {
        int         reqId;
        ReqType     type;           // READ / WRITE / INVALIDATE / EVICT
        std::string machineId;      // Requesting machine's serial ID
        int         blockId;        // Target cache block
        int         priority;       // Informational priority (0 = normal, 1 = high)
        std::string timestamp;      // Arrival time

        AccessRequest()
            : reqId(-1), type(ReqType::READ_REQ), blockId(-1), priority(0) {
            timestamp = getCurrentTimestamp();
        }

        AccessRequest(int id, ReqType t, const std::string& machine,
                      int block, int prio = 0)
            : reqId(id), type(t), machineId(machine), blockId(block), priority(prio) {
            timestamp = getCurrentTimestamp();
        }
    };

// ─────────────────────────────────────────────────────────────────────────────
// CLASS: AccessPipeline
// ─────────────────────────────────────────────────────────────────────────────
    class AccessPipeline {
    private:
        // KEY DSA: std::queue enforces FIFO ordering
        std::queue<AccessRequest> pipeline_;
        int nextReqId_;
        int totalProcessed_;
        int maxCapacity_;

    public:
        explicit AccessPipeline(int maxCapacity = MAX_QUEUE_SIZE);
        ~AccessPipeline() = default;

        // ── Core Queue Operations ─────────────────────────────────────────────

        /**
         * enqueue – Add request to the BACK of the queue. O(1).
         * Demonstrates: push operation on std::queue.
         */
        bool enqueue(ReqType type, const std::string& machineId,
                     int blockId, int priority = 0);

        /**
         * dequeue – Remove and return request from the FRONT. O(1).
         * Demonstrates: pop + front operations on std::queue.
         */
        AccessRequest dequeue();

        /**
         * peek – View front request without removing it. O(1).
         */
        const AccessRequest& peek() const;

        // ── Bulk Operations ───────────────────────────────────────────────────

        /**
         * processAll – Dequeue and process all pending requests.
         * Returns the list of processed requests.
         * Time: O(R)
         */
        std::vector<AccessRequest> processAll();

        // ── Queries ───────────────────────────────────────────────────────────
        bool isEmpty()          const;
        int  getSize()          const;
        int  getTotalProcessed()const;
        int  getMaxCapacity()   const;

        // ── Display ───────────────────────────────────────────────────────────
        void display()          const;
        void displayStats()     const;

        // ── Persistence ───────────────────────────────────────────────────────
        bool saveToFile(const std::string& filename)  const;
        bool loadFromFile(const std::string& filename);
    };

} // namespace CacheSync

#endif // ACCESS_PIPELINE_H
