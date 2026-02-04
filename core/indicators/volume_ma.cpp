// ============================================================================
// 📄 core/indicators/volume_ma.cpp
// Mục đích: Implement Volume Moving Average calculations
// ============================================================================

#include "indicators.h"
#include <cmath>
#include <stdexcept>

namespace chart {
  namespace indicators {
    
    // ========================================================================
    // calculateVolumeMA: Volume Moving Average
    // ========================================================================
    std::vector<double> calculateVolumeMA(
      const std::vector<double>& volumes,
      int period
    ) {
      // Validate input
      if (volumes.empty()) {
        return {};
      }
      
      if (period < 1) {
        throw std::invalid_argument("Period must be >= 1");
      }
      
      if (period > volumes.size()) {
        throw std::invalid_argument("Period cannot exceed data size");
      }
      
      std::vector<double> result;
      result.reserve(volumes.size());
      
      // First (period - 1) values are NaN
      for (int i = 0; i < period - 1; i++) {
        result.push_back(std::nan(""));
      }
      
      // Calculate Volume MA from position (period - 1) onwards
      for (int i = period - 1; i < static_cast<int>(volumes.size()); i++) {
        // Calculate sum of last 'period' volumes
        double sum = 0.0;
        for (int j = i - period + 1; j <= i; j++) {
          sum += volumes[j];
        }
        
        // Average = sum / period
        double vma = sum / period;
        result.push_back(vma);
      }
      
      return result;
    }
    
  } // namespace indicators
} // namespace chart

