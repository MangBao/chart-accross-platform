// ============================================================================
// 📄 core/indicators/williamsr.cpp
// Mục đích: Implement Williams %R calculations
// ============================================================================

#include "indicators.h"
#include <cmath>
#include <stdexcept>
#include <algorithm>

namespace chart {
  namespace indicators {
    
    // ========================================================================
    // calculateWilliamsR: Williams %R
    // ========================================================================
    std::vector<double> calculateWilliamsR(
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
        throw std::invalid_argument("Insufficient data for Williams %R calculation");
      }
      
      std::vector<double> result;
      result.reserve(closes.size());
      
      // First (period - 1) values are NaN
      for (int i = 0; i < period - 1; i++) {
        result.push_back(std::nan(""));
      }
      
      // Calculate Williams %R for each position
      for (int i = period - 1; i < static_cast<int>(closes.size()); i++) {
        // Find highest high and lowest low in the period
        double highestHigh = *std::max_element(highs.begin() + i - period + 1, highs.begin() + i + 1);
        double lowestLow = *std::min_element(lows.begin() + i - period + 1, lows.begin() + i + 1);
        
        // Williams %R = (Highest High - Close) / (Highest High - Lowest Low) * -100
        if (highestHigh == lowestLow) {
          result.push_back(-50.0);  // Neutral value when no range
        } else {
          double williamsR = ((highestHigh - closes[i]) / (highestHigh - lowestLow)) * -100.0;
          result.push_back(williamsR);
        }
      }
      
      return result;
    }
    
  } // namespace indicators
} // namespace chart

