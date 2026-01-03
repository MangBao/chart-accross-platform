// ============================================================================
// 📄 core/indicators/cci.cpp
// Mục đích: Implement CCI (Commodity Channel Index) calculations
// ============================================================================

#include "indicators.h"
#include <cmath>
#include <stdexcept>
#include <algorithm>

namespace chart {
  namespace indicators {
    
    // ========================================================================
    // calculateCCI: Commodity Channel Index
    // ========================================================================
    std::vector<double> calculateCCI(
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
      
      if (closes.size() < period) {
        throw std::invalid_argument("Insufficient data for CCI calculation");
      }
      
      std::vector<double> result;
      result.reserve(closes.size());
      
      // Calculate Typical Price (TP) = (High + Low + Close) / 3
      std::vector<double> tp;
      tp.reserve(closes.size());
      
      for (size_t i = 0; i < closes.size(); i++) {
        tp.push_back((highs[i] + lows[i] + closes[i]) / 3.0);
      }
      
      // First (period - 1) values are NaN
      for (int i = 0; i < period - 1; i++) {
        result.push_back(std::nan(""));
      }
      
      // Calculate CCI for each position
      for (int i = period - 1; i < static_cast<int>(closes.size()); i++) {
        // Calculate SMA of TP
        double sumTP = 0.0;
        for (int j = i - period + 1; j <= i; j++) {
          sumTP += tp[j];
        }
        double smaTP = sumTP / period;
        
        // Calculate Mean Deviation
        double sumDev = 0.0;
        for (int j = i - period + 1; j <= i; j++) {
          sumDev += std::abs(tp[j] - smaTP);
        }
        double meanDev = sumDev / period;
        
        // Calculate CCI
        // CCI = (TP - SMA(TP)) / (0.015 * Mean Deviation)
        if (meanDev == 0.0) {
          result.push_back(0.0);  // Avoid division by zero
        } else {
          double cci = (tp[i] - smaTP) / (0.015 * meanDev);
          result.push_back(cci);
        }
      }
      
      return result;
    }
    
  } // namespace indicators
} // namespace chart

