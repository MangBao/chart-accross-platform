// ============================================================================
// 📄 core/indicators/sar.cpp
// Mục đích: Implement SAR (Parabolic SAR) calculations
// ============================================================================

#include "indicators.h"
#include <cmath>
#include <stdexcept>
#include <algorithm>

namespace chart {
  namespace indicators {
    
    // ========================================================================
    // calculateSAR: Parabolic SAR
    // ========================================================================
    std::vector<double> calculateSAR(
      const std::vector<double>& highs,
      const std::vector<double>& lows,
      const std::vector<double>& closes,
      double acceleration,
      double maximum
    ) {
      // Validate input
      if (highs.empty() || lows.empty() || closes.empty()) {
        return {};
      }
      
      if (highs.size() != lows.size() || highs.size() != closes.size()) {
        throw std::invalid_argument("Highs, lows, and closes must have same size");
      }
      
      if (closes.size() < 2) {
        throw std::invalid_argument("Need at least 2 data points for SAR");
      }
      
      if (acceleration <= 0.0 || acceleration > maximum) {
        throw std::invalid_argument("Invalid acceleration factor");
      }
      
      if (maximum <= 0.0 || maximum > 1.0) {
        throw std::invalid_argument("Invalid maximum acceleration factor");
      }
      
      std::vector<double> result;
      result.reserve(closes.size());
      
      // Determine initial trend (uptrend if close[1] > close[0])
      bool uptrend = closes[1] > closes[0];
      
      // Initialize SAR
      double sar;
      if (uptrend) {
        sar = lows[0];  // Start at lowest low in uptrend
      } else {
        sar = highs[0];  // Start at highest high in downtrend
      }
      
      // Initialize Extreme Point (EP) and Acceleration Factor (AF)
      double ep = uptrend ? highs[1] : lows[1];
      double af = acceleration;
      
      // First value: SAR = first low/high
      result.push_back(sar);
      
      // Second value: initial SAR
      result.push_back(sar);
      
      // Calculate SAR for subsequent values
      for (size_t i = 2; i < closes.size(); i++) {
        // Calculate new SAR
        double newSAR = sar + af * (ep - sar);
        
        // Check for trend reversal
        bool newUptrend = uptrend;
        
        if (uptrend) {
          // In uptrend: SAR should be below low
          if (newSAR > lows[i - 1]) {
            newSAR = lows[i - 1];  // SAR cannot be above previous low
          }
          
          // Check for reversal
          if (newSAR > lows[i]) {
            // Reversal: switch to downtrend
            newUptrend = false;
            newSAR = ep;  // Start at previous EP (highest high)
            ep = lows[i];
            af = acceleration;
          } else {
            // Continue uptrend
            // Update EP if new high
            if (highs[i] > ep) {
              ep = highs[i];
              // Increase AF (but not beyond maximum)
              af = std::min(af + acceleration, maximum);
            }
          }
        } else {
          // In downtrend: SAR should be above high
          if (newSAR < highs[i - 1]) {
            newSAR = highs[i - 1];  // SAR cannot be below previous high
          }
          
          // Check for reversal
          if (newSAR < highs[i]) {
            // Reversal: switch to uptrend
            newUptrend = true;
            newSAR = ep;  // Start at previous EP (lowest low)
            ep = highs[i];
            af = acceleration;
          } else {
            // Continue downtrend
            // Update EP if new low
            if (lows[i] < ep) {
              ep = lows[i];
              // Increase AF (but not beyond maximum)
              af = std::min(af + acceleration, maximum);
            }
          }
        }
        
        sar = newSAR;
        uptrend = newUptrend;
        result.push_back(sar);
      }
      
      return result;
    }
    
  } // namespace indicators
} // namespace chart

