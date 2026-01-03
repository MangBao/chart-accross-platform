// ============================================================================
// 📄 core/indicators/atr.cpp
// Mục đích: Implement ATR (Average True Range) calculations
// ============================================================================

#include "indicators.h"
#include <cmath>
#include <stdexcept>
#include <algorithm>

namespace chart {
  namespace indicators {
    
    // ========================================================================
    // calculateATR: Average True Range
    // ========================================================================
    std::vector<double> calculateATR(
      const std::vector<double>& highs,
      const std::vector<double>& lows,
      const std::vector<double>& closes,
      int period
    ) {
      // Validate input
      if (highs.empty() || lows.empty() || closes.empty()) {
        return {};
      }
      
      if (highs.size() != lows.size() || highs.size() != closes.size()) {
        throw std::invalid_argument("Highs, lows, and closes must have same size");
      }
      
      if (period < 1) {
        throw std::invalid_argument("Period must be >= 1");
      }
      
      if (closes.size() < period + 1) {
        throw std::invalid_argument("Insufficient data for ATR calculation");
      }
      
      std::vector<double> result;
      result.reserve(closes.size());
      
      // Calculate True Range (TR)
      std::vector<double> tr;
      tr.reserve(closes.size() - 1);
      
      // First TR = High - Low (no previous close)
      tr.push_back(highs[0] - lows[0]);
      
      // Subsequent TR values
      for (size_t i = 1; i < closes.size(); i++) {
        // TR = max of:
        //   1. High - Low
        //   2. |High - Previous Close|
        //   3. |Low - Previous Close|
        double tr1 = highs[i] - lows[i];
        double tr2 = std::abs(highs[i] - closes[i - 1]);
        double tr3 = std::abs(lows[i] - closes[i - 1]);
        tr.push_back(std::max({tr1, tr2, tr3}));
      }
      
      // First (period - 1) values are NaN
      for (int i = 0; i < period - 1; i++) {
        result.push_back(std::nan(""));
      }
      
      // Calculate initial ATR (Simple Average of first period TR values)
      double atr = 0.0;
      for (int i = 0; i < period; i++) {
        atr += tr[i];
      }
      atr /= period;
      result.push_back(atr);
      
      // Calculate subsequent ATR using Wilder's smoothing method
      // ATR = (prevATR * (period - 1) + currentTR) / period
      for (size_t i = period; i < tr.size(); i++) {
        atr = (atr * (period - 1) + tr[i]) / period;
        result.push_back(atr);
      }
      
      return result;
    }
    
  } // namespace indicators
} // namespace chart

