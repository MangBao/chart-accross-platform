// ============================================================================
// 📄 core/indicators/roc.cpp
// Mục đích: Implement ROC (Rate of Change) calculations
// ============================================================================

#include "indicators.h"
#include <cmath>
#include <stdexcept>

namespace chart {
  namespace indicators {
    
    // ========================================================================
    // calculateROC: Rate of Change
    // ========================================================================
    std::vector<double> calculateROC(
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
        throw std::invalid_argument("Insufficient data for ROC calculation");
      }
      
      std::vector<double> result;
      result.reserve(closes.size());
      
      // First (period) values are NaN
      for (int i = 0; i < period; i++) {
        result.push_back(std::nan(""));
      }
      
      // Calculate ROC for each position
      // ROC = ((Close - Close[n periods ago]) / Close[n periods ago]) * 100
      for (size_t i = period; i < closes.size(); i++) {
        double prevClose = closes[i - period];
        
        if (prevClose == 0.0) {
          result.push_back(std::nan(""));  // Avoid division by zero
        } else {
          double roc = ((closes[i] - prevClose) / prevClose) * 100.0;
          result.push_back(roc);
        }
      }
      
      return result;
    }
    
  } // namespace indicators
} // namespace chart

