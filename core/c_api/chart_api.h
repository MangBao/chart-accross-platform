// ============================================================================
// 📄 core/c_api/chart_api.h
// Mục đích: C API surface cho tất cả indicators
// Được dùng bởi JSI binding, FFI, JNI, Objective-C
// ============================================================================

#ifndef CHART_API_H
#define CHART_API_H

#include <stdint.h>      // int32_t, uint64_t
#include <stddef.h>      // size_t
#include <stdbool.h>     // bool

#ifdef __cplusplus
extern "C" {
#endif

// ============================================================================
// TYPES
// ============================================================================

// Error codes
typedef enum {
  CHART_OK = 0,
  CHART_ERR_INVALID_INPUT = 1,
  CHART_ERR_INVALID_PERIOD = 2,
  CHART_ERR_INSUFFICIENT_DATA = 3,
  CHART_ERR_MEMORY = 4,
  CHART_ERR_UNKNOWN = 5
} ChartError;

// Result wrapper cho single array
typedef struct {
  ChartError error;
  double* data;        // allocated array [NaN, NaN, ..., value, ...]
  size_t length;       // array length
  char* message;       // error message (nếu có)
} DoubleArrayResult;

// Result wrapper cho MACD (3 arrays)
typedef struct {
  ChartError error;
  double* macd;        // DIF line
  double* signal;      // Signal line
  double* histogram;   // MACD - Signal
  size_t length;       // tất cả arrays có cùng length này
  char* message;
} MACDResult;

// Result wrapper cho KDJ (3 arrays)
typedef struct {
  ChartError error;
  double* k;
  double* d;
  double* j;
  size_t length;
  char* message;
} KDJResult;

// Result wrapper cho BOLL (3 arrays)
typedef struct {
  ChartError error;
  double* upper;
  double* middle;
  double* lower;
  size_t length;
  char* message;
} BOLLResult;

// Result wrapper cho DMI (4 arrays)
typedef struct {
  ChartError error;
  double* pdi;
  double* mdi;
  double* adx;
  double* adxr;
  size_t length;
  char* message;
} DMIResult;

// ============================================================================
// MEMORY MANAGEMENT
// ============================================================================

// Free any result that contains allocated memory
void chart_free_double_array_result(DoubleArrayResult* result);
void chart_free_macd_result(MACDResult* result);
void chart_free_kdj_result(KDJResult* result);
void chart_free_boll_result(BOLLResult* result);
void chart_free_dmi_result(DMIResult* result);

// ============================================================================
// INDICATORS: Moving Averages
// ============================================================================

// Simple Moving Average
DoubleArrayResult chart_calculate_ma(
  const double* closes,
  size_t length,
  int32_t period
);

// Exponential Moving Average
DoubleArrayResult chart_calculate_ema(
  const double* closes,
  size_t length,
  int32_t period
);

// Weighted Moving Average
DoubleArrayResult chart_calculate_wma(
  const double* closes,
  size_t length,
  int32_t period
);

// ============================================================================
// INDICATORS: MACD
// ============================================================================

// MACD (Moving Average Convergence Divergence)
// Default: fast=12, slow=26, signal=9
MACDResult chart_calculate_macd(
  const double* closes,
  size_t length,
  int32_t fast_period,
  int32_t slow_period,
  int32_t signal_period
);

// ============================================================================
// INDICATORS: RSI
// ============================================================================

// Relative Strength Index (0..100)
DoubleArrayResult chart_calculate_rsi(
  const double* closes,
  size_t length,
  int32_t period
);

// ============================================================================
// INDICATORS: KDJ
// ============================================================================

// KDJ (Stochastic Oscillator)
// Default: n=9, m1=3, m2=3
KDJResult chart_calculate_kdj(
  const double* highs,
  const double* lows,
  const double* closes,
  size_t length,
  int32_t n,
  int32_t m1,
  int32_t m2
);

// ============================================================================
// INDICATORS: Bollinger Bands
// ============================================================================

// Bollinger Bands (upper, middle, lower)
// Default: period=20, k=2.0
BOLLResult chart_calculate_boll(
  const double* closes,
  size_t length,
  int32_t period,
  double k
);

// ============================================================================
// INDICATORS: DMI
// ============================================================================

// Directional Movement Index (+DI, -DI, ADX, ADXR)
// Requires OHLC data
typedef struct {
  double open;
  double high;
  double low;
  double close;
} Candle;

DMIResult chart_calculate_dmi(
  const Candle* candles,
  size_t length,
  int32_t period
);

// ============================================================================
// UTILITY
// ============================================================================

// Get library version
const char* chart_get_version(void);

// Get last error message (static buffer, valid until next call)
const char* chart_get_last_error(void);

#ifdef __cplusplus
}
#endif

#endif // CHART_API_H

