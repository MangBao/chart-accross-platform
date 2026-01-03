// ============================================================================
// 📄 core/indicators/obv.cpp
// Mục đích: Implement OBV (On-Balance Volume) calculations
// ============================================================================

#include "indicators.h"
#include <cmath>
#include <stdexcept>

namespace chart {
  namespace indicators {
    
    // ========================================================================
    // calculateOBV: On-Balance Volume
    // ========================================================================
    std::vector<double> calculateOBV(
      const std::vector<double>& closes,
      const std::vector<double>& volumes
    ) {
      // Validate input
      if (closes.empty() || volumes.empty()) {
        return {};
      }
      
      if (closes.size() != volumes.size()) {
        throw std::invalid_argument("Closes and volumes must have same size");
      }
      
      if (closes.size() < 2) {
        throw std::invalid_argument("Need at least 2 data points for OBV");
      }
      
      std::vector<double> result;
      result.reserve(closes.size());
      
      // First value = first volume (or 0, depending on convention)
      // Common convention: OBV starts at 0
      double obv = 0.0;
      result.push_back(obv);
      
      // Calculate OBV for subsequent values
      for (size_t i = 1; i < closes.size(); i++) {
        if (closes[i] > closes[i - 1]) {
          // Price increased: add volume
          obv += volumes[i];
        } else if (closes[i] < closes[i - 1]) {
          // Price decreased: subtract volume
          obv -= volumes[i];
        }
        // If price unchanged, OBV stays the same
        
        result.push_back(obv);
      }
      
      return result;
    }
    
  } // namespace indicators
} // namespace chart

