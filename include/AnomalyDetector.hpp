/**
 * @file AnomalyDetector.hpp
 * @brief Anomaly detection strategy interfaces and statistical detector implementations.
 */

#pragma once

#include "LogEntry.hpp"
#include <cstddef>
#include <stdexcept>
#include <string>
#include <vector>

/**
 * @class AnomalyDetector
 * @brief Abstract base interface for log anomaly detection algorithms.
 */
class AnomalyDetector {
public:
    virtual ~AnomalyDetector() = default;

    /**
     * @brief Identifies anomalous entries in a sequence of server logs.
     * @param logs Input vector of parsed log records.
     * @return Zero-based indices of detected anomalous entries.
     */
    virtual std::vector<size_t> detect(const std::vector<LogEntry>& logs) const = 0;

    /**
     * @brief Returns the human-readable name of the detection algorithm.
     * @return Algorithm identifier string.
     */
    virtual std::string getName() const = 0;
};

/**
 * @class ZScoreDetector
 * @brief Detects latency outliers using standard score thresholding.
 */
class ZScoreDetector : public AnomalyDetector {
private:
    double threshold_; ///< Standard deviation multiplier cutoff.

public:
    /**
     * @brief Constructs a Z-Score detector with a configurable threshold.
     * @param threshold Number of standard deviations above/below mean to flag.
     * @throws std::invalid_argument If threshold is not positive.
     */
    explicit ZScoreDetector(double threshold = 1.8) : threshold_(threshold) {
        if (threshold <= 0.0) {
            throw std::invalid_argument("Z-Score threshold must be positive.");
        }
    }

    /**
     * @copydoc AnomalyDetector::detect
     */
    std::vector<size_t> detect(const std::vector<LogEntry>& logs) const override;

    /**
     * @copydoc AnomalyDetector::getName
     */
    std::string getName() const override { return "Z-Score"; }
};

/**
 * @class IQRDetector
 * @brief Detects latency outliers using the Interquartile Range (Tukey's fences) rule.
 */
class IQRDetector : public AnomalyDetector {
private:
    double multiplier_; ///< IQR fence scaling factor.

public:
    /**
     * @brief Constructs an IQR detector with a configurable fence multiplier.
     * @param multiplier Scaling factor applied to IQR (default 1.5).
     * @throws std::invalid_argument If multiplier is not positive.
     */
    explicit IQRDetector(double multiplier = 1.5) : multiplier_(multiplier) {
        if (multiplier <= 0.0) {
            throw std::invalid_argument("IQR multiplier must be positive.");
        }
    }

    /**
     * @copydoc AnomalyDetector::detect
     */
    std::vector<size_t> detect(const std::vector<LogEntry>& logs) const override;

    /**
     * @copydoc AnomalyDetector::getName
     */
    std::string getName() const override { return "IQR"; }
};