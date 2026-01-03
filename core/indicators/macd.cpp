// ============================================================================
// 📄 core/indicators/macd.cpp
// Mục đích: Implement MACD (Moving Average Convergence Divergence) calculations
// ============================================================================

#include "indicators.h"
#include <cmath>
#include <stdexcept>
#include <algorithm>

namespace chart {
  namespace indicators {
    
    // ========================================================================
    // calculateMACD: Moving Average Convergence Divergence
    // ========================================================================
    common::MACDResult calculateMACD(
      const std::vector<double>& closes,
      int fastPeriod,
      int slowPeriod,
      int signalPeriod
    ) {
      // Validate input
      if (closes.empty()) {
        return {{}, {}, {}};
      }
      
      if (fastPeriod < 1 || slowPeriod < 1 || signalPeriod < 1) {
        throw std::invalid_argument("Periods must be >= 1");
      }
      
      if (fastPeriod >= slowPeriod) {
        throw std::invalid_argument("Fast period must be less than slow period");
      }
      
      int minDataSize = slowPeriod + signalPeriod - 1;
      if (closes.size() < minDataSize) {
        throw std::invalid_argument("Insufficient data for MACD calculation");
      }
      
      // Calculate Fast EMA and Slow EMA
      auto fastEMA = calculateEMA(closes, fastPeriod);
      auto slowEMA = calculateEMA(closes, slowPeriod);
      
      // MACD line = Fast EMA - Slow EMA
      std::vector<double> macdLine;
      macdLine.reserve(closes.size());
      
      // Find the starting point (max of fastEMA and slowEMA NaN positions)
      int startIdx = std::max(slowPeriod - 1, fastPeriod - 1);
      
      // Fill NaN for positions before we can calculate MACD
      for (int i = 0; i < startIdx; i++) {
        macdLine.push_back(std::nan(""));
      }
      
      // Calculate MACD line
      for (int i = startIdx; i < closes.size(); i++) {
        if (std::isnan(fastEMA[i]) || std::isnan(slowEMA[i])) {
          macdLine.push_back(std::nan(""));
        } else {
          macdLine.push_back(fastEMA[i] - slowEMA[i]);
        }
      }
      
      // Calculate Signal line = EMA of MACD line
      std::vector<double> signalLine = calculateEMA(macdLine, signalPeriod);
      
      // Calculate Histogram = MACD - Signal
      std::vector<double> histogram;
      histogram.reserve(closes.size());
      
      int signalStartIdx = startIdx + signalPeriod - 1;
      for (int i = 0; i < signalStartIdx; i++) {
        histogram.push_back(std::nan(""));
      }
      
      for (int i = signalStartIdx; i < closes.size(); i++) {
        if (std::isnan(macdLine[i]) || std::isnan(signalLine[i])) {
          histogram.push_back(std::nan(""));
        } else {
          histogram.push_back(macdLine[i] - signalLine[i]);
        }
      }
      
      common::MACDResult result;
      result.macd = macdLine;
      result.signal = signalLine;
      result.histogram = histogram;
      
      return result;
    }
    
  } // namespace indicators
} // namespace chart

