/*
 * =============================================================================
 * FILE        : utils.h
 * PROJECT     : CacheSync – Distributed Memory Directory Cluster Core
 * DESCRIPTION : Utility functions for display formatting, timestamp,
 *               color output, and console UI rendering.
 * =============================================================================
 */

#pragma once
#ifndef UTILS_H
#define UTILS_H

#include <string>
#include <iostream>
#include <sstream>
#include <iomanip>
#include <ctime>
#include <chrono>

namespace CacheSync {

// ─────────────────────────────────────────────────────────────────────────────
// ANSI COLOR CODES (console colors for a polished UI)
// ─────────────────────────────────────────────────────────────────────────────
    namespace Color {
        const std::string RESET   = "\033[0m";
        const std::string BOLD    = "\033[1m";
        const std::string RED     = "\033[31m";
        const std::string GREEN   = "\033[32m";
        const std::string YELLOW  = "\033[33m";
        const std::string BLUE    = "\033[34m";
        const std::string MAGENTA = "\033[35m";
        const std::string CYAN    = "\033[36m";
        const std::string WHITE   = "\033[37m";
        const std::string BOLD_GREEN  = "\033[1;32m";
        const std::string BOLD_CYAN   = "\033[1;36m";
        const std::string BOLD_YELLOW = "\033[1;33m";
        const std::string BOLD_RED    = "\033[1;31m";
        const std::string BOLD_BLUE    = "\033[1;34m";
        const std::string BOLD_MAGENTA = "\033[1;35m";
    }

// ─────────────────────────────────────────────────────────────────────────────
// DISPLAY HELPERS
// ─────────────────────────────────────────────────────────────────────────────

    inline void printSeparator(char c = '=', int width = 60) {
        std::cout << Color::CYAN;
        for (int i = 0; i < width; ++i) std::cout << c;
        std::cout << Color::RESET << "\n";
    }

    inline void printHeader(const std::string& title) {
        printSeparator('=', 60);
        int padding = (60 - static_cast<int>(title.size())) / 2;
        if (padding < 0) padding = 0;
        std::cout << Color::BOLD_CYAN
                  << std::string(padding, ' ') << title
                  << Color::RESET << "\n";
        printSeparator('=', 60);
    }

    inline void printSubHeader(const std::string& title) {
        printSeparator('-', 50);
        std::cout << Color::BOLD_YELLOW << "  " << title << Color::RESET << "\n";
        printSeparator('-', 50);
    }

    inline void printSuccess(const std::string& msg) {
        std::cout << Color::BOLD_GREEN << "  [OK]  " << Color::RESET << msg << "\n";
    }

    inline void printError(const std::string& msg) {
        std::cout << Color::BOLD_RED << "  [ERR] " << Color::RESET << msg << "\n";
    }

    inline void printInfo(const std::string& msg) {
        std::cout << Color::BOLD_BLUE << "  [INF] " << Color::RESET << msg << "\n";
    }

    inline void printWarning(const std::string& msg) {
        std::cout << Color::BOLD_YELLOW << "  [WRN] " << Color::RESET << msg << "\n";
    }

// ─────────────────────────────────────────────────────────────────────────────
// TIMESTAMP
// ─────────────────────────────────────────────────────────────────────────────

    inline std::string getCurrentTimestamp() {
        auto now = std::chrono::system_clock::now();
        std::time_t t = std::chrono::system_clock::to_time_t(now);
        std::tm* tm_info = std::localtime(&t);
        std::ostringstream oss;
        oss << std::put_time(tm_info, "%Y-%m-%d %H:%M:%S");
        return oss.str();
    }

    inline long long getCurrentMillis() {
        return std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()
        ).count();
    }

// ─────────────────────────────────────────────────────────────────────────────
// STRING UTILITIES
// ─────────────────────────────────────────────────────────────────────────────

    inline std::string padRight(const std::string& s, int width) {
        if (static_cast<int>(s.size()) >= width) return s.substr(0, width);
        return s + std::string(width - s.size(), ' ');
    }

    inline std::string padLeft(const std::string& s, int width) {
        if (static_cast<int>(s.size()) >= width) return s.substr(0, width);
        return std::string(width - s.size(), ' ') + s;
    }

    inline bool isValidId(const std::string& id) {
        return !id.empty() && id.size() <= 32;
    }

    inline bool isPositiveInt(int val) {
        return val > 0;
    }

    inline void clearScreen() {
        std::cout << "\033[2J\033[1;1H";
    }

    inline void pressEnterToContinue() {
        std::cout << "\n" << Color::YELLOW
                  << "  Press Enter to continue..." << Color::RESET;
        std::cin.ignore();
        std::cin.get();
    }

} // namespace CacheSync

#endif // UTILS_H
