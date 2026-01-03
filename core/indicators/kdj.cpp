// ============================================================================
// 📄 core/indicators/kdj.cpp
// Mục đích: Implement KDJ (Stochastic Oscillator) calculations
// ============================================================================

#include "indicators.h"
#include <cmath>
#include <stdexcept>
#include <algorithm>

namespace chart {
  namespace indicators {
    
    // ========================================================================
    // calculateKDJ: Stochastic Oscillator (KDJ)
    // ========================================================================
    common::KDJResult calculateKDJ(
      const std::vector<double>& highs,
      const std::vector<double>& lows,
      const std::vector<double>& closes,
      int period,
      int kSmooth,
      int dSmooth
    ) {
      // Validate input
      if (highs.empty() || lows.empty() || closes.empty()) {
        return {{}, {}, {}};
      }
      
      if (highs.size() != lows.size() || highs.size() != closes.size()) {
        throw std::invalid_argument("Highs, lows, and closes must have same size");
      }
      
      if (period < 1 || kSmooth < 1 || dSmooth < 1) {
        throw std::invalid_argument("Periods must be >= 1");
      }
      
      int minDataSize = period + kSmooth + dSmooth - 2;
      if (closes.size() < minDataSize) {
        throw std::invalid_argument("Insufficient data for KDJ calculation");
      }
      
      std::vector<double> kValues;
      std::vector<double> dValues;
      std::vector<double> jValues;
      
      kValues.reserve(closes.size());
      dValues.reserve(closes.size());
      jValues.reserve(closes.size());
      
      // Calculate raw %K (RSV - Raw Stochastic Value)
      std::vector<double> rsv;
      rsv.reserve(closes.size());
      
      for (int i = 0; i < period - 1; i++) {
        rsv.push_back(std::nan(""));
      }
      
      for (int i = period - 1; i < closes.size(); i++) {
        // Find highest high and lowest low in the period
        double highestHigh = *std::max_element(highs.begin() + i - period + 1, highs.begin() + i + 1);
        double lowestLow = *std::min_element(lows.begin() + i - period + 1, lows.begin() + i + 1);
        
        if (highestHigh == lowestLow) {
          rsv.push_back(50.0);  // Neutral value when no range
        } else {
          double rsvValue = ((closes[i] - lowestLow) / (highestHigh - lowestLow)) * 100.0;
          rsv.push_back(rsvValue);
        }
      }
      
      // Calculate %K = smoothed RSV
      // First calculate raw K values
      std::vector<double> rawK;
      rawK.reserve(closes.size());
      
      for (int i = 0; i < period - 1; i++) {
        rawK.push_back(std::nan(""));
      }
      
      // First K value = first RSV value
      if (!std::isnan(rsv[period - 1])) {
        rawK.push_back(rsv[period - 1]);
      } else {
        rawK.push_back(std::nan(""));
      }
      
      // Subsequent K values = smoothed RSV
      // K = (prevK * (kSmooth - 1) + currentRSV) / kSmooth
      for (int i = period; i < closes.size(); i++) {
        if (std::isnan(rsv[i]) || std::isnan(rawK[i - 1])) {
          rawK.push_back(std::nan(""));
        } else {
          double kValue = (rawK[i - 1] * (kSmooth - 1) + rsv[i]) / kSmooth;
          rawK.push_back(kValue);
        }
      }
      
      // Copy rawK to kValues
      kValues = rawK;
      
      // Calculate %D = MA of K
      // First (period - 1 + kSmooth - 1) values are NaN
      int dStartIdx = period - 1 + kSmooth - 1;
      
      // Initialize dValues with NaN
      for (int i = 0; i < closes.size(); i++) {
        if (i < dStartIdx) {
          dValues.push_back(std::nan(""));
        } else {
          // Calculate D as moving average of K
          double sum = 0.0;
          int count = 0;
          
          for (int j = i - dSmooth + 1; j <= i; j++) {
            if (j >= 0 && j < static_cast<int>(rawK.size()) && !std::isnan(rawK[j])) {
              sum += rawK[j];
              count++;
            }
          }
          
          if (count == dSmooth) {
            dValues.push_back(sum / dSmooth);
          } else {
            dValues.push_back(std::nan(""));
          }
        }
      }
      
      // Calculate %J = 3*K - 2*D
      for (size_t i = 0; i < closes.size(); i++) {
        if (std::isnan(kValues[i]) || std::isnan(dValues[i])) {
          jValues.push_back(std::nan(""));
        } else {
          jValues.push_back(3.0 * kValues[i] - 2.0 * dValues[i]);
        }
      }
      
      common::KDJResult result;
      result.k = kValues;
      result.d = dValues;
      result.j = jValues;
      
      return result;
    }
    
  } // namespace indicators
} // namespace chart

