// ============================================================================
// 📄 core/indicators/rsi.cpp
// Mục đích: Implement RSI (Relative Strength Index) calculations
// ============================================================================

#include "indicators.h"
#include <cmath>
#include <stdexcept>
#include <algorithm>

namespace chart {
  namespace indicators {
    
    // ========================================================================
    // calculateRSI: Relative Strength Index
    // ========================================================================
    std::vector<double> calculateRSI(
      const std::vector<double>& closes,
      int period
    ) {
      // Validate input
      if (closes.empty()) {
        return {};
      }
      
      if (period < 1) {
        throw std::invalid_argument("Period must be >= 1");
      }
      
      if (closes.size() < period + 1) {
        throw std::invalid_argument("Insufficient data for RSI calculation");
      }
      
      std::vector<double> result;
      result.reserve(closes.size());
      
      // First (period) values are NaN (need period+1 to calculate first RSI)
      for (int i = 0; i < period; i++) {
        result.push_back(std::nan(""));
      }
      
      // Calculate price changes
      std::vector<double> gains;
      std::vector<double> losses;
      gains.reserve(closes.size() - 1);
      losses.reserve(closes.size() - 1);
      
      for (size_t i = 1; i < closes.size(); i++) {
        double change = closes[i] - closes[i - 1];
        gains.push_back(change > 0 ? change : 0.0);
        losses.push_back(change < 0 ? -change : 0.0);
      }
      
      // Calculate initial average gain and loss (Simple Average)
      double avgGain = 0.0;
      double avgLoss = 0.0;
      
      for (int i = 0; i < period; i++) {
        avgGain += gains[i];
        avgLoss += losses[i];
      }
      
      avgGain /= period;
      avgLoss /= period;
      
      // Calculate first RSI
      if (avgLoss == 0.0) {
        result.push_back(100.0);  // All gains, RSI = 100
      } else {
        double rs = avgGain / avgLoss;
        double rsi = 100.0 - (100.0 / (1.0 + rs));
        result.push_back(rsi);
      }
      
      // Calculate subsequent RSIs using Wilder's smoothing method
      // avgGain = (prevAvgGain * (period - 1) + currentGain) / period
      // avgLoss = (prevAvgLoss * (period - 1) + currentLoss) / period
      
      for (size_t i = period; i < gains.size(); i++) {
        avgGain = (avgGain * (period - 1) + gains[i]) / period;
        avgLoss = (avgLoss * (period - 1) + losses[i]) / period;
        
        if (avgLoss == 0.0) {
          result.push_back(100.0);
        } else {
          double rs = avgGain / avgLoss;
          double rsi = 100.0 - (100.0 / (1.0 + rs));
          result.push_back(rsi);
        }
      }
      
      return result;
    }
    
  } // namespace indicators
} // namespace chart

