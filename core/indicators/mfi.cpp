// ============================================================================
// 📄 core/indicators/mfi.cpp
// Mục đích: Implement MFI (Money Flow Index) calculations
// ============================================================================

#include "indicators.h"
#include <cmath>
#include <stdexcept>

namespace chart {
  namespace indicators {
    
    // ========================================================================
    // calculateMFI: Money Flow Index
    // ========================================================================
    std::vector<double> calculateMFI(
      const std::vector<double>& highs,
      const std::vector<double>& lows,
      const std::vector<double>& closes,
      const std::vector<double>& volumes,
      int period
    ) {
      // Validate input
      if (highs.empty() || lows.empty() || closes.empty() || volumes.empty()) {
        return {};
      }
      
      if (highs.size() != lows.size() || highs.size() != closes.size() || 
          highs.size() != volumes.size()) {
        throw std::invalid_argument("All input vectors must have same size");
      }
      
      if (period < 1) {
        throw std::invalid_argument("Period must be >= 1");
      }
      
      if (closes.size() < period + 1) {
        throw std::invalid_argument("Insufficient data for MFI calculation");
      }
      
      std::vector<double> result;
      result.reserve(closes.size());
      
      // Calculate Typical Price (TP) = (High + Low + Close) / 3
      std::vector<double> tp;
      tp.reserve(closes.size());
      
      for (size_t i = 0; i < closes.size(); i++) {
        tp.push_back((highs[i] + lows[i] + closes[i]) / 3.0);
      }
      
      // Calculate Raw Money Flow = TP * Volume
      std::vector<double> rawMoneyFlow;
      rawMoneyFlow.reserve(closes.size());
      
      for (size_t i = 0; i < closes.size(); i++) {
        rawMoneyFlow.push_back(tp[i] * volumes[i]);
      }
      
      // First (period) values are NaN
      for (int i = 0; i < period; i++) {
        result.push_back(std::nan(""));
      }
      
      // Calculate initial Positive and Negative Money Flow
      double positiveMoneyFlow = 0.0;
      double negativeMoneyFlow = 0.0;
      
      for (int i = 1; i <= period; i++) {
        if (tp[i] > tp[i - 1]) {
          positiveMoneyFlow += rawMoneyFlow[i];
        } else if (tp[i] < tp[i - 1]) {
          negativeMoneyFlow += rawMoneyFlow[i];
        }
        // If TP unchanged, no change to positive/negative flow
      }
      
      // Calculate first MFI
      if (negativeMoneyFlow == 0.0) {
        result.push_back(100.0);  // All positive flow
      } else {
        double moneyFlowRatio = positiveMoneyFlow / negativeMoneyFlow;
        double mfi = 100.0 - (100.0 / (1.0 + moneyFlowRatio));
        result.push_back(mfi);
      }
      
      // Calculate subsequent MFI using Wilder's smoothing method
      for (size_t i = period + 1; i < closes.size(); i++) {
        // Update positive and negative money flow
        if (tp[i] > tp[i - 1]) {
          positiveMoneyFlow = (positiveMoneyFlow * (period - 1) + rawMoneyFlow[i]) / period;
          negativeMoneyFlow = (negativeMoneyFlow * (period - 1)) / period;
        } else if (tp[i] < tp[i - 1]) {
          positiveMoneyFlow = (positiveMoneyFlow * (period - 1)) / period;
          negativeMoneyFlow = (negativeMoneyFlow * (period - 1) + rawMoneyFlow[i]) / period;
        } else {
          // TP unchanged: both flows decay
          positiveMoneyFlow = (positiveMoneyFlow * (period - 1)) / period;
          negativeMoneyFlow = (negativeMoneyFlow * (period - 1)) / period;
        }
        
        // Calculate MFI
        if (negativeMoneyFlow == 0.0) {
          result.push_back(100.0);
        } else {
          double moneyFlowRatio = positiveMoneyFlow / negativeMoneyFlow;
          double mfi = 100.0 - (100.0 / (1.0 + moneyFlowRatio));
          result.push_back(mfi);
        }
      }
      
      return result;
    }
    
  } // namespace indicators
} // namespace chart

