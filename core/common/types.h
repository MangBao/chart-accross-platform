// ============================================================================
// 📄 core/common/types.h
// Mục đích: Định nghĩa các common types
// ============================================================================

#ifndef TYPES_H
#define TYPES_H

#include <vector>
#include <cmath>
#include <string>

namespace chart {
  namespace common {
    
    // ========== PRICE TYPES ==========
    using Price = double;           // Giá: 10.5, 11.2, etc
    using Volume = double;          // Khối lượng: 1000000, etc
    using Timestamp = long;         // Unix timestamp: 1640000000
    
    // ========== INDICATOR CONFIG ==========
    struct MAConfig {
      int period;                   // MA period: 5, 10, 20, 30
      std::string name;             // "MA5", "MA10", etc (optional)
    };
    
    struct EMAConfig {
      int period;
      std::string name;
    };
    
    struct MACDConfig {
      int fastPeriod = 12;          // MACD fast EMA
      int slowPeriod = 26;          // MACD slow EMA
      int signalPeriod = 9;         // MACD signal line
    };
    
    // ========== RESULT STRUCTURES ==========
    struct MACDResult {
      std::vector<double> macd;     // MACD line
      std::vector<double> signal;   // Signal line
      std::vector<double> histogram;// MACD - Signal
    };
    
    struct BollingerResult {
      std::vector<double> upper;    // Upper band
      std::vector<double> mid;      // Middle band (SMA)
      std::vector<double> lower;    // Lower band
    };
    
    struct KDJResult {
      std::vector<double> k;        // K line
      std::vector<double> d;        // D line (MA of K)
      std::vector<double> j;        // J line (3*K - 2*D)
    };
    
    struct DMIResult {
      std::vector<double> plusDI;   // +DI (Positive Directional Indicator)
      std::vector<double> minusDI;  // -DI (Negative Directional Indicator)
      std::vector<double> adx;      // ADX (Average Directional Index)
    };
    
    struct IchimokuResult {
      std::vector<double> tenkan;   // Tenkan-sen (Conversion Line)
      std::vector<double> kijun;    // Kijun-sen (Base Line)
      std::vector<double> senkouA;  // Senkou Span A (Leading Span A)
      std::vector<double> senkouB;  // Senkou Span B (Leading Span B)
      std::vector<double> chikou;   // Chikou Span (Lagging Span)
    };
    
    struct StochasticResult {
      std::vector<double> k;        // %K line
      std::vector<double> d;        // %D line (MA of %K)
    };
    
    // ========== ERROR HANDLING ==========
    enum class ErrorCode {
      OK = 0,
      INVALID_INPUT = 1,
      INVALID_PERIOD = 2,
      INSUFFICIENT_DATA = 3,
      CALCULATION_ERROR = 4
    };
    
    struct Result {
      ErrorCode error;
      std::vector<double> data;
      std::string message;
    };
    
  } // namespace common
} // namespace chart

#endif // TYPES_H

