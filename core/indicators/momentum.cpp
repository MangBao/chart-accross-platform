// ============================================================================
// 📄 core/indicators/momentum.cpp
// Mục đích: Implement Momentum Indicator calculations
// ============================================================================

#include "indicators.h"
#include <cmath>
#include <stdexcept>

namespace chart {
  namespace indicators {
    
    // ========================================================================
    // calculateMomentum: Momentum Indicator
    // ========================================================================
    std::vector<double> calculateMomentum(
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
        throw std::invalid_argument("Insufficient data for Momentum calculation");
      }
      
      std::vector<double> result;
      result.reserve(closes.size());
      
      // First (period) values are NaN
      for (int i = 0; i < period; i++) {
        result.push_back(std::nan(""));
      }
      
      // Calculate Momentum for each position
      // Momentum = Close - Close[n periods ago]
      for (size_t i = period; i < closes.size(); i++) {
        double momentum = closes[i] - closes[i - period];
        result.push_back(momentum);
      }
      
      return result;
    }
    
  } // namespace indicators
} // namespace chart

