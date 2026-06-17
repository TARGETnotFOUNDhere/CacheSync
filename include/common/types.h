/*
 * =============================================================================
 * FILE        : types.h
 * PROJECT     : CacheSync – Distributed Memory Directory Cluster Core
 * DESCRIPTION : Global enumerations, type aliases, and constants used
 *               across all modules of the CacheSync system.
 * AUTHOR      : B.Tech CSE – DSA Using C++ Project
 * =============================================================================
 */

#pragma once
#ifndef TYPES_H
#define TYPES_H

#include <string>
#include <ctime>

// ─────────────────────────────────────────────────────────────────────────────
// SYSTEM CONSTANTS
// ─────────────────────────────────────────────────────────────────────────────
namespace CacheSync {

    constexpr int    MAX_PAGES        = 1024;
    constexpr int    MAX_MACHINES     = 64;
    constexpr int    MAX_LOG_ENTRIES  = 500;
    constexpr int    MAX_QUEUE_SIZE   = 256;
    constexpr int    INF_LATENCY      = 999999;
    constexpr int    BLOCK_SIZE       = 4096;   // bytes – standard memory page
    const std::string VERSION         = "1.0.0";
    const std::string PROJECT_NAME    = "CacheSync – Distributed Memory Directory Cluster Core";

// ─────────────────────────────────────────────────────────────────────────────
// PAGE STATE (mirrors MESI cache coherence protocol)
// ─────────────────────────────────────────────────────────────────────────────
    enum class PageState {
        INVALID,        // Not present in any cache
        SHARED,         // Present in one or more caches – read-only
        EXCLUSIVE,      // Present in exactly one cache – clean copy
        MODIFIED        // Present in one cache – dirty (not written back)
    };

    inline std::string pageStateToString(PageState s) {
        switch (s) {
            case PageState::INVALID:   return "INVALID";
            case PageState::SHARED:    return "SHARED";
            case PageState::EXCLUSIVE: return "EXCLUSIVE";
            case PageState::MODIFIED:  return "MODIFIED";
            default:                   return "UNKNOWN";
        }
    }

// ─────────────────────────────────────────────────────────────────────────────
// OPERATION TYPE – for History Log entries
// ─────────────────────────────────────────────────────────────────────────────
    enum class OpType {
        READ,
        WRITE,
        INVALIDATE,
        EVICT,
        FETCH,
        UPDATE,
        REGISTER,
        DEREGISTER
    };

    inline std::string opTypeToString(OpType op) {
        switch (op) {
            case OpType::READ:         return "READ";
            case OpType::WRITE:        return "WRITE";
            case OpType::INVALIDATE:   return "INVALIDATE";
            case OpType::EVICT:        return "EVICT";
            case OpType::FETCH:        return "FETCH";
            case OpType::UPDATE:       return "UPDATE";
            case OpType::REGISTER:     return "REGISTER";
            case OpType::DEREGISTER:   return "DEREGISTER";
            default:                   return "UNKNOWN";
        }
    }

// ─────────────────────────────────────────────────────────────────────────────
// REQUEST TYPE – for Access Pipeline
// ─────────────────────────────────────────────────────────────────────────────
    enum class ReqType {
        READ_REQ,
        WRITE_REQ,
        INVALIDATE_REQ,
        EVICT_REQ
    };

    inline std::string reqTypeToString(ReqType r) {
        switch (r) {
            case ReqType::READ_REQ:        return "READ";
            case ReqType::WRITE_REQ:       return "WRITE";
            case ReqType::INVALIDATE_REQ:  return "INVALIDATE";
            case ReqType::EVICT_REQ:       return "EVICT";
            default:                       return "UNKNOWN";
        }
    }

// ─────────────────────────────────────────────────────────────────────────────
// MACHINE STATUS
// ─────────────────────────────────────────────────────────────────────────────
    enum class MachineStatus {
        ONLINE,
        OFFLINE,
        BUSY,
        MAINTENANCE
    };

    inline std::string machineStatusToString(MachineStatus ms) {
        switch (ms) {
            case MachineStatus::ONLINE:      return "ONLINE";
            case MachineStatus::OFFLINE:     return "OFFLINE";
            case MachineStatus::BUSY:        return "BUSY";
            case MachineStatus::MAINTENANCE: return "MAINTENANCE";
            default:                         return "UNKNOWN";
        }
    }

// ─────────────────────────────────────────────────────────────────────────────
// PARTITION TYPE – for Alignment Controller BST
// ─────────────────────────────────────────────────────────────────────────────
    enum class PartitionType {
        PRIMARY,
        SECONDARY,
        CACHE_REGION,
        SWAP_SPACE
    };

    inline std::string partitionTypeToString(PartitionType pt) {
        switch (pt) {
            case PartitionType::PRIMARY:      return "PRIMARY";
            case PartitionType::SECONDARY:    return "SECONDARY";
            case PartitionType::CACHE_REGION: return "CACHE_REGION";
            case PartitionType::SWAP_SPACE:   return "SWAP_SPACE";
            default:                          return "UNKNOWN";
        }
    }

} // namespace CacheSync

#endif // TYPES_H
