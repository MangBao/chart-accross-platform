// ============================================================================
// 📄 core/indicators/adx.cpp
// Mục đích: Implement ADX (Average Directional Index) standalone calculations
// ============================================================================

#include "indicators.h"
#include <cmath>
#include <stdexcept>

namespace chart {
  namespace indicators {
    
    // ========================================================================
    // calculateADX: Average Directional Index (Standalone)
    // ========================================================================
    std::vector<double> calculateADX(
      const std::vector<double>& highs,
      const std::vector<double>& lows,
      const std::vector<double>& closes,
      int period
    ) {
      // Use DMI calculation and extract only ADX
      auto dmiResult = calculateDMI(highs, lows, closes, period);
      return dmiResult.adx;
    }
    
  } // namespace indicators
} // namespace chart

