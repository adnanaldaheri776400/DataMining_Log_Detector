/**
 * @file LogEntry.hpp
 * @brief Data model representing a single parsed server access log record.
 */

#pragma once

#include <string>

/**
 * @struct LogEntry
 * @brief Holds normalized telemetry fields extracted from a server log entry.
 */
struct LogEntry {
    std::string timestamp;   ///< ISO-8601 or formatted timestamp of the request.
    std::string ip_address;  ///< Client IPv4/IPv6 address that initiated the request.
    double response_time_ms; ///< Server processing latency in milliseconds.
    int bytes_sent;          ///< Payload size transferred to the client in bytes.
};