// ============================================================================
// 📄 core/indicators/stochastic.cpp
// Mục đích: Implement Stochastic Oscillator calculations
// ============================================================================

#include "indicators.h"
#include <cmath>
#include <stdexcept>
#include <algorithm>

namespace chart {
  namespace indicators {
    
    // ========================================================================
    // calculateStochastic: Stochastic Oscillator
    // ========================================================================
    common::StochasticResult calculateStochastic(
      const std::vector<double>& highs,
      const std::vector<double>& lows,
      const std::vector<double>& closes,
      int kPeriod,
      int dPeriod
    ) {
      // Validate input
      if (highs.empty() || lows.empty() || closes.empty()) {
        return {{}, {}};
      }
      
      if (highs.size() != lows.size() || highs.size() != closes.size()) {
        throw std::invalid_argument("Highs, lows, and closes must have same size");
      }
      
      if (kPeriod < 1 || dPeriod < 1) {
        throw std::invalid_argument("Periods must be >= 1");
      }
      
      if (closes.size() < kPeriod) {
        throw std::invalid_argument("Insufficient data for Stochastic calculation");
      }
      
      std::vector<double> kValues;
      std::vector<double> dValues;
      
      kValues.reserve(closes.size());
      dValues.reserve(closes.size());
      
      // First (kPeriod - 1) values are NaN
      for (int i = 0; i < kPeriod - 1; i++) {
        kValues.push_back(std::nan(""));
        dValues.push_back(std::nan(""));
      }
      
      // Calculate %K for each position
      for (int i = kPeriod - 1; i < static_cast<int>(closes.size()); i++) {
        // Find highest high and lowest low in the period
        double highestHigh = *std::max_element(highs.begin() + i - kPeriod + 1, highs.begin() + i + 1);
        double lowestLow = *std::min_element(lows.begin() + i - kPeriod + 1, lows.begin() + i + 1);
        
        // %K = ((Close - Lowest Low) / (Highest High - Lowest Low)) * 100
        if (highestHigh == lowestLow) {
          kValues.push_back(50.0);  // Neutral value when no range
        } else {
          double kValue = ((closes[i] - lowestLow) / (highestHigh - lowestLow)) * 100.0;
          kValues.push_back(kValue);
        }
      }
      
      // Calculate %D = Moving Average of %K
      // First (kPeriod - 1 + dPeriod - 1) values are NaN
      int dStartIdx = kPeriod - 1 + dPeriod - 1;
      
      // Initialize dValues
      for (int i = 0; i < static_cast<int>(closes.size()); i++) {
        if (i < dStartIdx) {
          dValues.push_back(std::nan(""));
        } else {
          // Calculate %D as moving average of %K
          double sum = 0.0;
          int count = 0;
          
          for (int j = i - dPeriod + 1; j <= i; j++) {
            if (j >= 0 && j < static_cast<int>(kValues.size()) && !std::isnan(kValues[j])) {
              sum += kValues[j];
              count++;
            }
          }
          
          if (count == dPeriod) {
            dValues.push_back(sum / dPeriod);
          } else {
            dValues.push_back(std::nan(""));
          }
        }
      }
      
      common::StochasticResult result;
      result.k = kValues;
      result.d = dValues;
      
      return result;
    }
    
  } // namespace indicators
} // namespace chart

