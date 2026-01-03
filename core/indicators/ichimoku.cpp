// ============================================================================
// 📄 core/indicators/ichimoku.cpp
// Mục đích: Implement Ichimoku Cloud calculations
// ============================================================================

#include "indicators.h"
#include <cmath>
#include <stdexcept>
#include <algorithm>

namespace chart {
  namespace indicators {
    
    // ========================================================================
    // calculateIchimoku: Ichimoku Cloud
    // ========================================================================
    common::IchimokuResult calculateIchimoku(
      const std::vector<double>& highs,
      const std::vector<double>& lows,
      const std::vector<double>& closes,
      int tenkanPeriod,
      int kijunPeriod,
      int senkouBPeriod
    ) {
      // Validate input
      if (highs.empty() || lows.empty() || closes.empty()) {
        return {{}, {}, {}, {}, {}};
      }
      
      if (highs.size() != lows.size() || highs.size() != closes.size()) {
        throw std::invalid_argument("Highs, lows, and closes must have same size");
      }
      
      if (tenkanPeriod < 1 || kijunPeriod < 1 || senkouBPeriod < 1) {
        throw std::invalid_argument("Periods must be >= 1");
      }
      
      int maxPeriod = std::max({tenkanPeriod, kijunPeriod, senkouBPeriod});
      if (closes.size() < maxPeriod) {
        throw std::invalid_argument("Insufficient data for Ichimoku calculation");
      }
      
      std::vector<double> tenkan;
      std::vector<double> kijun;
      std::vector<double> senkouA;
      std::vector<double> senkouB;
      std::vector<double> chikou;
      
      tenkan.reserve(closes.size());
      kijun.reserve(closes.size());
      senkouA.reserve(closes.size());
      senkouB.reserve(closes.size());
      chikou.reserve(closes.size());
      
      // Calculate Tenkan-sen (Conversion Line)
      // Tenkan = (Highest High + Lowest Low) / 2 (period 9)
      for (int i = 0; i < static_cast<int>(closes.size()); i++) {
        if (i < tenkanPeriod - 1) {
          tenkan.push_back(std::nan(""));
        } else {
          double highestHigh = *std::max_element(highs.begin() + i - tenkanPeriod + 1, highs.begin() + i + 1);
          double lowestLow = *std::min_element(lows.begin() + i - tenkanPeriod + 1, lows.begin() + i + 1);
          tenkan.push_back((highestHigh + lowestLow) / 2.0);
        }
      }
      
      // Calculate Kijun-sen (Base Line)
      // Kijun = (Highest High + Lowest Low) / 2 (period 26)
      for (int i = 0; i < static_cast<int>(closes.size()); i++) {
        if (i < kijunPeriod - 1) {
          kijun.push_back(std::nan(""));
        } else {
          double highestHigh = *std::max_element(highs.begin() + i - kijunPeriod + 1, highs.begin() + i + 1);
          double lowestLow = *std::min_element(lows.begin() + i - kijunPeriod + 1, lows.begin() + i + 1);
          kijun.push_back((highestHigh + lowestLow) / 2.0);
        }
      }
      
      // Calculate Senkou Span A (Leading Span A)
      // Senkou A = (Tenkan + Kijun) / 2 (shifted 26 periods forward)
      int shiftPeriod = kijunPeriod;  // Typically 26
      for (int i = 0; i < static_cast<int>(closes.size()); i++) {
        if (i < shiftPeriod || std::isnan(tenkan[i - shiftPeriod]) || std::isnan(kijun[i - shiftPeriod])) {
          senkouA.push_back(std::nan(""));
        } else {
          senkouA.push_back((tenkan[i - shiftPeriod] + kijun[i - shiftPeriod]) / 2.0);
        }
      }
      
      // Calculate Senkou Span B (Leading Span B)
      // Senkou B = (Highest High + Lowest Low) / 2 (period 52, shifted 26 periods forward)
      for (int i = 0; i < static_cast<int>(closes.size()); i++) {
        if (i < shiftPeriod + senkouBPeriod - 1) {
          senkouB.push_back(std::nan(""));
        } else {
          int baseIdx = i - shiftPeriod;
          double highestHigh = *std::max_element(highs.begin() + baseIdx - senkouBPeriod + 1, highs.begin() + baseIdx + 1);
          double lowestLow = *std::min_element(lows.begin() + baseIdx - senkouBPeriod + 1, lows.begin() + baseIdx + 1);
          senkouB.push_back((highestHigh + lowestLow) / 2.0);
        }
      }
      
      // Calculate Chikou Span (Lagging Span)
      // Chikou = Close (shifted 26 periods backward)
      for (int i = 0; i < static_cast<int>(closes.size()); i++) {
        if (i + shiftPeriod >= static_cast<int>(closes.size())) {
          chikou.push_back(std::nan(""));
        } else {
          chikou.push_back(closes[i + shiftPeriod]);
        }
      }
      
      common::IchimokuResult result;
      result.tenkan = tenkan;
      result.kijun = kijun;
      result.senkouA = senkouA;
      result.senkouB = senkouB;
      result.chikou = chikou;
      
      return result;
    }
    
  } // namespace indicators
} // namespace chart

