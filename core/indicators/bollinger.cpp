// ============================================================================
// 📄 core/indicators/bollinger.cpp
// Mục đích: Implement Bollinger Bands calculations
// ============================================================================

#include "indicators.h"
#include <cmath>
#include <stdexcept>
#include <numeric>
#include <algorithm>

namespace chart {
  namespace indicators {
    
    // ========================================================================
    // calculateBollinger: Bollinger Bands
    // ========================================================================
    common::BollingerResult calculateBollinger(
      const std::vector<double>& closes,
      int period,
      double multiplier
    ) {
      // Validate input
      if (closes.empty()) {
        return {{}, {}, {}};
      }
      
      if (period < 1) {
        throw std::invalid_argument("Period must be >= 1");
      }
      
      if (period > closes.size()) {
        throw std::invalid_argument("Period cannot exceed data size");
      }
      
      if (multiplier < 0) {
        throw std::invalid_argument("Multiplier must be >= 0");
      }
      
      // Calculate middle band (SMA)
      auto middleBand = calculateMA(closes, period);
      
      std::vector<double> upperBand;
      std::vector<double> lowerBand;
      
      upperBand.reserve(closes.size());
      lowerBand.reserve(closes.size());
      
      // First (period - 1) values are NaN
      for (int i = 0; i < period - 1; i++) {
        upperBand.push_back(std::nan(""));
        lowerBand.push_back(std::nan(""));
      }
      
      // Calculate upper and lower bands
      for (int i = period - 1; i < closes.size(); i++) {
        if (std::isnan(middleBand[i])) {
          upperBand.push_back(std::nan(""));
          lowerBand.push_back(std::nan(""));
          continue;
        }
        
        // Calculate standard deviation
        double mean = middleBand[i];
        double sumSquaredDiff = 0.0;
        
        for (int j = i - period + 1; j <= i; j++) {
          double diff = closes[j] - mean;
          sumSquaredDiff += diff * diff;
        }
        
        double variance = sumSquaredDiff / period;
        double stdDev = std::sqrt(variance);
        
        // Upper band = middle + (multiplier * stdDev)
        // Lower band = middle - (multiplier * stdDev)
        upperBand.push_back(mean + multiplier * stdDev);
        lowerBand.push_back(mean - multiplier * stdDev);
      }
      
      common::BollingerResult result;
      result.upper = upperBand;
      result.mid = middleBand;
      result.lower = lowerBand;
      
      return result;
    }
    
  } // namespace indicators
} // namespace chart

