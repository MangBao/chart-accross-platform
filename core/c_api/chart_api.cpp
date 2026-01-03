// ============================================================================
// 📄 core/c_api/chart_api.cpp
// Mục đích: Implement C API bằng cách gọi C++ indicators
// ============================================================================

#include "chart_api.h"
#include "../indicators/indicators.h"
#include "../common/types.h"
#include <cstring>
#include <new>
#include <vector>

using namespace chart::indicators;
using namespace chart::common;

// Static buffer cho error messages
static char g_last_error[256] = {0};

// Helper: tạo DoubleArrayResult từ std::vector
static DoubleArrayResult make_double_array_result(
  const std::vector<double>& vec,
  ChartError err = CHART_OK,
  const char* msg = nullptr
) {
  DoubleArrayResult res;
  res.error = err;
  res.length = vec.size();
  
  if (vec.empty()) {
    res.data = nullptr;
  } else {
    try {
      res.data = new double[vec.size()];
      std::copy(vec.begin(), vec.end(), res.data);
    } catch (...) {
      res.error = CHART_ERR_MEMORY;
      res.data = nullptr;
      res.length = 0;
      msg = "Memory allocation failed";
    }
  }
  
  if (msg) {
    std::strncpy(g_last_error, msg, sizeof(g_last_error) - 1);
    res.message = g_last_error;
  } else {
    res.message = nullptr;
  }
  
  return res;
}

// ============================================================================
// MEMORY MANAGEMENT
// ============================================================================

void chart_free_double_array_result(DoubleArrayResult* result) {
  if (!result) return;
  if (result->data) {
    delete[] result->data;
    result->data = nullptr;
  }
  result->length = 0;
  result->message = nullptr;
}

void chart_free_macd_result(MACDResult* result) {
  if (!result) return;
  if (result->macd) delete[] result->macd;
  if (result->signal) delete[] result->signal;
  if (result->histogram) delete[] result->histogram;
  result->macd = nullptr;
  result->signal = nullptr;
  result->histogram = nullptr;
  result->length = 0;
  result->message = nullptr;
}

void chart_free_kdj_result(KDJResult* result) {
  if (!result) return;
  if (result->k) delete[] result->k;
  if (result->d) delete[] result->d;
  if (result->j) delete[] result->j;
  result->k = nullptr;
  result->d = nullptr;
  result->j = nullptr;
  result->length = 0;
  result->message = nullptr;
}

void chart_free_boll_result(BOLLResult* result) {
  if (!result) return;
  if (result->upper) delete[] result->upper;
  if (result->middle) delete[] result->middle;
  if (result->lower) delete[] result->lower;
  result->upper = nullptr;
  result->middle = nullptr;
  result->lower = nullptr;
  result->length = 0;
  result->message = nullptr;
}

void chart_free_dmi_result(DMIResult* result) {
  if (!result) return;
  if (result->pdi) delete[] result->pdi;
  if (result->mdi) delete[] result->mdi;
  if (result->adx) delete[] result->adx;
  if (result->adxr) delete[] result->adxr;
  result->pdi = nullptr;
  result->mdi = nullptr;
  result->adx = nullptr;
  result->adxr = nullptr;
  result->length = 0;
  result->message = nullptr;
}

// ============================================================================
// MOVING AVERAGES
// ============================================================================

DoubleArrayResult chart_calculate_ma(
  const double* closes,
  size_t length,
  int32_t period
) {
  if (!closes || length == 0) {
    return make_double_array_result({}, CHART_ERR_INVALID_INPUT, "Empty data");
  }
  if (period < 1 || period > (int32_t)length) {
    return make_double_array_result({}, CHART_ERR_INVALID_PERIOD, "Invalid period");
  }
  
  try {
    std::vector<double> closes_vec(closes, closes + length);
    auto result = calculateMA(closes_vec, period);
    return make_double_array_result(result, CHART_OK);
  } catch (const std::exception& e) {
    return make_double_array_result({}, CHART_ERR_UNKNOWN, e.what());
  }
}

DoubleArrayResult chart_calculate_ema(
  const double* closes,
  size_t length,
  int32_t period
) {
  if (!closes || length == 0) {
    return make_double_array_result({}, CHART_ERR_INVALID_INPUT, "Empty data");
  }
  if (period < 1 || period > (int32_t)length) {
    return make_double_array_result({}, CHART_ERR_INVALID_PERIOD, "Invalid period");
  }
  
  try {
    std::vector<double> closes_vec(closes, closes + length);
    auto result = calculateEMA(closes_vec, period);
    return make_double_array_result(result, CHART_OK);
  } catch (const std::exception& e) {
    return make_double_array_result({}, CHART_ERR_UNKNOWN, e.what());
  }
}

DoubleArrayResult chart_calculate_wma(
  const double* closes,
  size_t length,
  int32_t period
) {
  if (!closes || length == 0) {
    return make_double_array_result({}, CHART_ERR_INVALID_INPUT, "Empty data");
  }
  if (period < 1 || period > (int32_t)length) {
    return make_double_array_result({}, CHART_ERR_INVALID_PERIOD, "Invalid period");
  }
  
  try {
    std::vector<double> closes_vec(closes, closes + length);
    auto result = calculateWMA(closes_vec, period);
    return make_double_array_result(result, CHART_OK);
  } catch (const std::exception& e) {
    return make_double_array_result({}, CHART_ERR_UNKNOWN, e.what());
  }
}

// ============================================================================
// MACD
// ============================================================================

MACDResult chart_calculate_macd(
  const double* closes,
  size_t length,
  int32_t fast_period,
  int32_t slow_period,
  int32_t signal_period
) {
  MACDResult res;
  res.error = CHART_OK;
  res.macd = nullptr;
  res.signal = nullptr;
  res.histogram = nullptr;
  res.length = 0;
  res.message = nullptr;
  
  if (!closes || length == 0) {
    res.error = CHART_ERR_INVALID_INPUT;
    res.message = "Empty data";
    return res;
  }
  
  try {
    std::vector<double> closes_vec(closes, closes + length);
    auto result = calculateMACD(closes_vec, fast_period, slow_period, signal_period);
    
    res.length = result.macd.size();
    
    if (!result.macd.empty()) {
      res.macd = new double[result.macd.size()];
      std::copy(result.macd.begin(), result.macd.end(), res.macd);
    }
    
    if (!result.signal.empty()) {
      res.signal = new double[result.signal.size()];
      std::copy(result.signal.begin(), result.signal.end(), res.signal);
    }
    
    if (!result.histogram.empty()) {
      res.histogram = new double[result.histogram.size()];
      std::copy(result.histogram.begin(), result.histogram.end(), res.histogram);
    }
  } catch (const std::exception& e) {
    res.error = CHART_ERR_UNKNOWN;
    std::strncpy(g_last_error, e.what(), sizeof(g_last_error) - 1);
    res.message = g_last_error;
  }
  
  return res;
}

// ============================================================================
// RSI
// ============================================================================

DoubleArrayResult chart_calculate_rsi(
  const double* closes,
  size_t length,
  int32_t period
) {
  if (!closes || length == 0) {
    return make_double_array_result({}, CHART_ERR_INVALID_INPUT, "Empty data");
  }
  if (period < 1 || period > (int32_t)length) {
    return make_double_array_result({}, CHART_ERR_INVALID_PERIOD, "Invalid period");
  }
  
  try {
    std::vector<double> closes_vec(closes, closes + length);
    auto result = calculateRSI(closes_vec, period);
    return make_double_array_result(result, CHART_OK);
  } catch (const std::exception& e) {
    return make_double_array_result({}, CHART_ERR_UNKNOWN, e.what());
  }
}

// ============================================================================
// KDJ
// ============================================================================

KDJResult chart_calculate_kdj(
  const double* highs,
  const double* lows,
  const double* closes,
  size_t length,
  int32_t n,
  int32_t m1,
  int32_t m2
) {
  KDJResult res;
  res.error = CHART_OK;
  res.k = nullptr;
  res.d = nullptr;
  res.j = nullptr;
  res.length = 0;
  res.message = nullptr;
  
  if (!highs || !lows || !closes || length == 0) {
    res.error = CHART_ERR_INVALID_INPUT;
    res.message = "Invalid data";
    return res;
  }
  
  try {
    std::vector<double> highs_vec(highs, highs + length);
    std::vector<double> lows_vec(lows, lows + length);
    std::vector<double> closes_vec(closes, closes + length);
    
    auto result = calculateKDJ(highs_vec, lows_vec, closes_vec, n, m1, m2);
    
    res.length = result.k.size();
    
    res.k = new double[result.k.size()];
    std::copy(result.k.begin(), result.k.end(), res.k);
    
    res.d = new double[result.d.size()];
    std::copy(result.d.begin(), result.d.end(), res.d);
    
    res.j = new double[result.j.size()];
    std::copy(result.j.begin(), result.j.end(), res.j);
  } catch (const std::exception& e) {
    res.error = CHART_ERR_UNKNOWN;
    std::strncpy(g_last_error, e.what(), sizeof(g_last_error) - 1);
    res.message = g_last_error;
  }
  
  return res;
}

// ============================================================================
// BOLLINGER BANDS
// ============================================================================

BOLLResult chart_calculate_boll(
  const double* closes,
  size_t length,
  int32_t period,
  double k
) {
  BOLLResult res;
  res.error = CHART_OK;
  res.upper = nullptr;
  res.middle = nullptr;
  res.lower = nullptr;
  res.length = 0;
  res.message = nullptr;
  
  if (!closes || length == 0) {
    res.error = CHART_ERR_INVALID_INPUT;
    res.message = "Empty data";
    return res;
  }
  
  try {
    std::vector<double> closes_vec(closes, closes + length);
    auto result = calculateBollinger(closes_vec, period, k);
    
    res.length = result.upper.size();
    
    res.upper = new double[result.upper.size()];
    std::copy(result.upper.begin(), result.upper.end(), res.upper);
    
    res.middle = new double[result.mid.size()];
    std::copy(result.mid.begin(), result.mid.end(), res.middle);
    
    res.lower = new double[result.lower.size()];
    std::copy(result.lower.begin(), result.lower.end(), res.lower);
  } catch (const std::exception& e) {
    res.error = CHART_ERR_UNKNOWN;
    std::strncpy(g_last_error, e.what(), sizeof(g_last_error) - 1);
    res.message = g_last_error;
  }
  
  return res;
}

// ============================================================================
// DMI
// ============================================================================

DMIResult chart_calculate_dmi(
  const Candle* candles,
  size_t length,
  int32_t period
) {
  DMIResult res;
  res.error = CHART_OK;
  res.pdi = nullptr;
  res.mdi = nullptr;
  res.adx = nullptr;
  res.adxr = nullptr;
  res.length = 0;
  res.message = nullptr;
  
  if (!candles || length == 0) {
    res.error = CHART_ERR_INVALID_INPUT;
    res.message = "Invalid candle data";
    return res;
  }
  
  try {
    // Convert C Candle struct to vectors for C++ function
    std::vector<double> highs, lows, closes;
    for (size_t i = 0; i < length; ++i) {
      highs.push_back(candles[i].high);
      lows.push_back(candles[i].low);
      closes.push_back(candles[i].close);
    }
    
    auto result = calculateDMI(highs, lows, closes, period);
    
    res.length = result.plusDI.size();
    
    res.pdi = new double[result.plusDI.size()];
    std::copy(result.plusDI.begin(), result.plusDI.end(), res.pdi);
    
    res.mdi = new double[result.minusDI.size()];
    std::copy(result.minusDI.begin(), result.minusDI.end(), res.mdi);
    
    res.adx = new double[result.adx.size()];
    std::copy(result.adx.begin(), result.adx.end(), res.adx);
    
    // ADXR is not in current implementation, so we'll use ADX as placeholder
    // In real implementation, ADXR would be calculated as smoothed ADX
    res.adxr = new double[result.adx.size()];
    std::copy(result.adx.begin(), result.adx.end(), res.adxr);
  } catch (const std::exception& e) {
    res.error = CHART_ERR_UNKNOWN;
    std::strncpy(g_last_error, e.what(), sizeof(g_last_error) - 1);
    res.message = g_last_error;
  }
  
  return res;
}

// ============================================================================
// UTILITY
// ============================================================================

const char* chart_get_version(void) {
  return "1.0.0";
}

const char* chart_get_last_error(void) {
  return g_last_error[0] != '\0' ? g_last_error : "No error";
}

