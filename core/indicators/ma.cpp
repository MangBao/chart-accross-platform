// ============================================================================
// 📄 core/indicators/ma.cpp
// Mục đích: Implement Moving Average calculations
// ============================================================================

#include "indicators.h"
#include <numeric>      // std::accumulate
#include <cmath>        // std::nan
#include <stdexcept>    // std::invalid_argument

namespace chart {
  namespace indicators {
    
    // ========================================================================
    // calculateMA: Simple Moving Average
    // ========================================================================
    std::vector<double> calculateMA(
      const std::vector<double>& closes,
      int period
    ) {
      // ===== STEP 1: VALIDATE INPUT =====
      if (closes.empty()) {
        // Return empty vector if no data
        return {};
      }
      
      if (period < 1) {
        // Period must be at least 1
        throw std::invalid_argument("Period must be >= 1");
      }
      
      if (period > closes.size()) {
        // Period can't be bigger than data size
        throw std::invalid_argument("Period cannot exceed data size");
      }
      
      // ===== STEP 2: INITIALIZE RESULT VECTOR =====
      std::vector<double> result;
      result.reserve(closes.size());  // Pre-allocate memory for efficiency
      
      // ===== STEP 3: FILL WITH NaN FOR FIRST (PERIOD - 1) CANDLES =====
      // We need at least 'period' candles to calculate MA
      // So first (period - 1) values are NaN (Not a Number)
      for (int i = 0; i < period - 1; i++) {
        result.push_back(std::nan(""));  // NaN = not calculated
      }
      
      // ===== STEP 4: CALCULATE MA FROM POSITION (PERIOD - 1) ONWARDS =====
      // Algorithm:
      //   MA = (P1 + P2 + ... + Pn) / n
      //   where n = period
      
      for (int i = period - 1; i < closes.size(); i++) {
        // Calculate sum of last 'period' values
        // Example: MA20 for candle 20 = (price[0] + price[1] + ... + price[19]) / 20
        
        double sum = 0;
        for (int j = i - period + 1; j <= i; j++) {
          sum += closes[j];
        }
        
        // Average = sum / period
        double ma = sum / period;
        result.push_back(ma);
      }
      
      // ===== STEP 5: RETURN RESULT =====
      return result;
    }
    
    
    // ========================================================================
    // calculateEMA: Exponential Moving Average
    // ========================================================================
    std::vector<double> calculateEMA(
      const std::vector<double>& closes,
      int period
    ) {
      // Validate input
      if (closes.empty()) {
        return {};
      }
      
      if (period < 1 || period > closes.size()) {
        throw std::invalid_argument("Invalid period");
      }
      
      std::vector<double> result;
      result.reserve(closes.size());
      
      // Calculate multiplier: k = 2 / (period + 1)
      // Example: for period=12, k = 2/13 ≈ 0.1538
      double k = 2.0 / (period + 1);
      
      // ===== First (period - 1) values are NaN =====
      for (int i = 0; i < period - 1; i++) {
        result.push_back(std::nan(""));
      }
      
      // ===== First EMA = SMA (for starting point) =====
      // For position (period - 1), EMA = SMA
      double sum = 0;
      for (int i = 0; i < period; i++) {
        sum += closes[i];
      }
      double ema = sum / period;
      result.push_back(ema);
      
      // ===== Calculate subsequent EMAs =====
      // EMA_today = (Price_today - EMA_yesterday) * k + EMA_yesterday
      for (int i = period; i < closes.size(); i++) {
        ema = (closes[i] - ema) * k + ema;
        result.push_back(ema);
      }
      
      return result;
    }
    
    
    // ========================================================================
    // calculateWMA: Weighted Moving Average
    // ========================================================================
    std::vector<double> calculateWMA(
      const std::vector<double>& closes,
      int period
    ) {
      // Validate input
      if (closes.empty()) {
        return {};
      }
      
      if (period < 1 || period > closes.size()) {
        throw std::invalid_argument("Invalid period");
      }
      
      std::vector<double> result;
      result.reserve(closes.size());
      
      // First (period - 1) values are NaN
      for (int i = 0; i < period - 1; i++) {
        result.push_back(std::nan(""));
      }
      
      // Calculate divisor: 1 + 2 + 3 + ... + period
      // Formula: period * (period + 1) / 2
      double divisor = period * (period + 1.0) / 2.0;
      
      // Calculate WMA for each position
      for (int i = period - 1; i < closes.size(); i++) {
        double weighted_sum = 0;
        
        // Weight recent values more (weight increases toward end)
        for (int j = 0; j < period; j++) {
          // Weight: 1 for oldest, 2, 3, ..., period for most recent
          int weight = j + 1;
          int index = i - period + 1 + j;
          weighted_sum += closes[index] * weight;
        }
        
        double wma = weighted_sum / divisor;
        result.push_back(wma);
      }
      
      return result;
    }
    
  } // namespace indicators
} // namespace chart

