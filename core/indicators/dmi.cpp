// ============================================================================
// 📄 core/indicators/dmi.cpp
// Mục đích: Implement DMI (Directional Movement Index) calculations
// ============================================================================

#include "indicators.h"
#include <cmath>
#include <stdexcept>
#include <algorithm>

namespace chart {
  namespace indicators {
    
    // ========================================================================
    // calculateDMI: Directional Movement Index
    // ========================================================================
    common::DMIResult calculateDMI(
      const std::vector<double>& highs,
      const std::vector<double>& lows,
      const std::vector<double>& closes,
      int period
    ) {
      // Validate input
      if (highs.empty() || lows.empty() || closes.empty()) {
        return {{}, {}, {}};
      }
      
      if (highs.size() != lows.size() || highs.size() != closes.size()) {
        throw std::invalid_argument("Highs, lows, and closes must have same size");
      }
      
      if (period < 1) {
        throw std::invalid_argument("Period must be >= 1");
      }
      
      if (closes.size() < period + 1) {
        throw std::invalid_argument("Insufficient data for DMI calculation");
      }
      
      std::vector<double> plusDI;
      std::vector<double> minusDI;
      std::vector<double> adx;
      
      plusDI.reserve(closes.size());
      minusDI.reserve(closes.size());
      adx.reserve(closes.size());
      
      // First (period) values are NaN
      for (int i = 0; i < period; i++) {
        plusDI.push_back(std::nan(""));
        minusDI.push_back(std::nan(""));
        adx.push_back(std::nan(""));
      }
      
      // Calculate True Range (TR) and Directional Movement (+DM, -DM)
      std::vector<double> tr;
      std::vector<double> plusDM;
      std::vector<double> minusDM;
      
      tr.reserve(closes.size() - 1);
      plusDM.reserve(closes.size() - 1);
      minusDM.reserve(closes.size() - 1);
      
      // First TR, +DM, -DM
      for (size_t i = 1; i < closes.size(); i++) {
        // True Range = max of:
        //   1. High - Low
        //   2. |High - Previous Close|
        //   3. |Low - Previous Close|
        double tr1 = highs[i] - lows[i];
        double tr2 = std::abs(highs[i] - closes[i - 1]);
        double tr3 = std::abs(lows[i] - closes[i - 1]);
        tr.push_back(std::max({tr1, tr2, tr3}));
        
        // +DM = High[i] - High[i-1] if positive and > |Low[i] - Low[i-1]|
        //       otherwise 0
        double highDiff = highs[i] - highs[i - 1];
        double lowDiff = lows[i - 1] - lows[i];  // Note: reversed for comparison
        
        if (highDiff > lowDiff && highDiff > 0) {
          plusDM.push_back(highDiff);
        } else {
          plusDM.push_back(0.0);
        }
        
        // -DM = Low[i-1] - Low[i] if positive and > |High[i] - High[i-1]|
        //       otherwise 0
        if (lowDiff > highDiff && lowDiff > 0) {
          minusDM.push_back(lowDiff);
        } else {
          minusDM.push_back(0.0);
        }
      }
      
      // Calculate smoothed TR, +DM, -DM using Wilder's smoothing
      // Initial values = sum of first period
      double smoothedTR = 0.0;
      double smoothedPlusDM = 0.0;
      double smoothedMinusDM = 0.0;
      
      for (int i = 0; i < period; i++) {
        smoothedTR += tr[i];
        smoothedPlusDM += plusDM[i];
        smoothedMinusDM += minusDM[i];
      }
      
      // Calculate first +DI and -DI
      if (smoothedTR == 0.0) {
        plusDI.push_back(0.0);
        minusDI.push_back(0.0);
      } else {
        plusDI.push_back((smoothedPlusDM / smoothedTR) * 100.0);
        minusDI.push_back((smoothedMinusDM / smoothedTR) * 100.0);
      }
      
      // Calculate subsequent smoothed values and DI
      for (size_t i = period; i < tr.size(); i++) {
        // Wilder's smoothing:
        // smoothed = (prevSmoothed * (period - 1) + current) / period
        smoothedTR = (smoothedTR * (period - 1) + tr[i]) / period;
        smoothedPlusDM = (smoothedPlusDM * (period - 1) + plusDM[i]) / period;
        smoothedMinusDM = (smoothedMinusDM * (period - 1) + minusDM[i]) / period;
        
        if (smoothedTR == 0.0) {
          plusDI.push_back(0.0);
          minusDI.push_back(0.0);
        } else {
          plusDI.push_back((smoothedPlusDM / smoothedTR) * 100.0);
          minusDI.push_back((smoothedMinusDM / smoothedTR) * 100.0);
        }
      }
      
      // Calculate DX (Directional Index) and ADX (Average DX)
      // DX = |+DI - -DI| / (+DI + -DI) * 100
      std::vector<double> dx;
      dx.reserve(plusDI.size());
      
      for (size_t i = period; i < plusDI.size(); i++) {
        double diSum = plusDI[i] + minusDI[i];
        if (diSum == 0.0) {
          dx.push_back(0.0);
        } else {
          double dxValue = std::abs(plusDI[i] - minusDI[i]) / diSum * 100.0;
          dx.push_back(dxValue);
        }
      }
      
      // ADX = Moving Average of DX
      // First (period - 1) ADX values are NaN
      for (int i = 0; i < period - 1; i++) {
        adx.push_back(std::nan(""));
      }
      
      // Calculate initial ADX (simple average of first period DX values)
      if (dx.size() >= period) {
        double sumDX = 0.0;
        for (int i = 0; i < period; i++) {
          sumDX += dx[i];
        }
        adx.push_back(sumDX / period);
        
        // Calculate subsequent ADX using Wilder's smoothing
        for (size_t i = period; i < dx.size(); i++) {
          double adxValue = (adx.back() * (period - 1) + dx[i]) / period;
          adx.push_back(adxValue);
        }
      }
      
      // Pad ADX to match size (if needed)
      while (adx.size() < closes.size()) {
        adx.push_back(std::nan(""));
      }
      
      common::DMIResult result;
      result.plusDI = plusDI;
      result.minusDI = minusDI;
      result.adx = adx;
      
      return result;
    }
    
  } // namespace indicators
} // namespace chart

