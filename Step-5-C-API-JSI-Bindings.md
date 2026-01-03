# 📚 BƯỚC 5: C API / JSI Bindings cho React Native

---

## 🎯 Mục Tiêu Bước 5

Tạo **C API surface** và **JSI (JavaScript Interface) binding** để React Native có thể:
- ✅ Call C++ indicator functions từ JavaScript
- ✅ Pass data (closes[], highs[], lows[], etc) từ JS → C++
- ✅ Nhận kết quả (arrays, objects) từ C++ → JS
- ✅ Handle errors gracefully
- ✅ Maintain type safety

---

## 1. Hiểu JSI Bridge Architecture

### **Flow: React Native → C++ → Results**

```
┌────────────────────────────────────┐
│   React Native (JavaScript)        │
│                                    │
│  import { ChartLibrary } from ...  │
│  ChartLibrary.calculateMA(...)     │
└────────────────┬───────────────────┘
                 │
        Call JSI function (JS boundary)
                 │
┌────────────────▼───────────────────┐
│   JSI Binding Layer (C++)          │
│   bindings/react-native/          │
│   jsi_bindings.cpp                │
│                                    │
│  • Extract args from Runtime      │
│  • Call C++ functions             │
│  • Convert results to JS objects  │
│  • Return to JavaScript           │
└────────────────┬───────────────────┘
                 │
      Call native C++ function
                 │
┌────────────────▼───────────────────┐
│   C++ Core Logic                  │
│   core/indicators/                │
│   calculateMA(), calculateMACD()  │
│   ... etc                         │
│                                   │
│  Returns: std::vector<double>    │
│  or struct Result { ... }        │
└────────────────────────────────────┘
```

---

## 2. Tạo C API Header (C Surface)

### **File: core/c_api/chart_api.h**

Đây là **C language interface** (không C++!) để binding dễ hơn.

```cpp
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
```

---

## 3. Implement C API (C Wrapper)

### **File: core/c_api/chart_api.cpp**

```cpp
// ============================================================================
// 📄 core/c_api/chart_api.cpp
// Mục đích: Implement C API bằng cách gọi C++ indicators
// ============================================================================

#include "chart_api.h"
#include "../indicators/indicators.h"
#include "../data/candle.h"
#include <cstring>
#include <new>

using namespace chart::indicators;
using namespace chart::data;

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
    
    res.length = result.K.size();
    
    res.k = new double[result.K.size()];
    std::copy(result.K.begin(), result.K.end(), res.k);
    
    res.d = new double[result.D.size()];
    std::copy(result.D.begin(), result.D.end(), res.d);
    
    res.j = new double[result.J.size()];
    std::copy(result.J.begin(), result.J.end(), res.j);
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
    auto result = calculateBOLL(closes_vec, period, k);
    
    res.length = result.upper.size();
    
    res.upper = new double[result.upper.size()];
    std::copy(result.upper.begin(), result.upper.end(), res.upper);
    
    res.middle = new double[result.middle.size()];
    std::copy(result.middle.begin(), result.middle.end(), res.middle);
    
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
    // Convert C Candle struct to C++ Candle
    std::vector<chart::data::Candle> candles_vec;
    for (size_t i = 0; i < length; ++i) {
      chart::data::Candle c;
      c.open = candles[i].open;
      c.high = candles[i].high;
      c.low = candles[i].low;
      c.close = candles[i].close;
      candles_vec.push_back(c);
    }
    
    auto result = calculateDMI(candles_vec, period);
    
    res.length = result.pdi.size();
    
    res.pdi = new double[result.pdi.size()];
    std::copy(result.pdi.begin(), result.pdi.end(), res.pdi);
    
    res.mdi = new double[result.mdi.size()];
    std::copy(result.mdi.begin(), result.mdi.end(), res.mdi);
    
    res.adx = new double[result.adx.size()];
    std::copy(result.adx.begin(), result.adx.end(), res.adx);
    
    res.adxr = new double[result.adxr.size()];
    std::copy(result.adxr.begin(), result.adxr.end(), res.adxr);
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
```

---

## 4. Tạo JSI Bindings

### **File: bindings/react-native/jsi_bindings.cpp**

```cpp
// ============================================================================
// 📄 bindings/react-native/jsi_bindings.cpp
// Mục đích: React Native JSI bridge
// Kết nối JavaScript → C API
// ============================================================================

#include <jsi/jsi.h>
#include "../../core/c_api/chart_api.h"
#include <cmath>
#include <vector>

using namespace facebook::jsi;

// Helper: Convert JSI Array → C++ vector<double>
static std::vector<double> jsArrayToVector(Runtime& rt, const Array& arr) {
  std::vector<double> result;
  size_t len = arr.size(rt);
  for (size_t i = 0; i < len; ++i) {
    Value v = arr.getValueAtIndex(rt, i);
    if (v.isNumber()) {
      result.push_back(v.asNumber());
    } else {
      result.push_back(std::nan(""));
    }
  }
  return result;
}

// Helper: Convert C vector → JSI Array
static Array vectorToJSArray(Runtime& rt, const std::vector<double>& vec) {
  Array arr(rt, vec.size());
  for (size_t i = 0; i < vec.size(); ++i) {
    double v = vec[i];
    arr.setValueAtIndex(rt, i, Value(v));
  }
  return arr;
}

// ============================================================================
// JSI FUNCTION: calculateMA
// ============================================================================
void installCalculateMA(Runtime& rt, Object& module) {
  module.setProperty(
    rt,
    "calculateMA",
    Function::createFromHostFunction(
      rt,
      PropNameID::forAscii(rt, "calculateMA"),
      2,  // closes[], period
      [](Runtime& rt, const Value& thisVal, const Value* args, size_t count) -> Value {
        if (count < 2) {
          throw JSError(rt, "calculateMA requires 2 arguments: closes[], period");
        }

        Array closesArr = args[0].asObject(rt).asArray(rt);
        int32_t period = (int32_t)args[1].asNumber();

        auto closes_vec = jsArrayToVector(rt, closesArr);
        
        DoubleArrayResult cres = chart_calculate_ma(
          closes_vec.data(),
          closes_vec.size(),
          period
        );

        if (cres.error != CHART_OK) {
          throw JSError(rt, cres.message ? cres.message : "Unknown error");
        }

        Array jsResult(rt, cres.length);
        for (size_t i = 0; i < cres.length; ++i) {
          jsResult.setValueAtIndex(rt, i, Value(cres.data[i]));
        }
        
        chart_free_double_array_result(&cres);
        return jsResult;
      }
    )
  );
}

// ============================================================================
// JSI FUNCTION: calculateEMA
// ============================================================================
void installCalculateEMA(Runtime& rt, Object& module) {
  module.setProperty(
    rt,
    "calculateEMA",
    Function::createFromHostFunction(
      rt,
      PropNameID::forAscii(rt, "calculateEMA"),
      2,
      [](Runtime& rt, const Value& thisVal, const Value* args, size_t count) -> Value {
        if (count < 2) {
          throw JSError(rt, "calculateEMA requires 2 arguments: closes[], period");
        }

        Array closesArr = args[0].asObject(rt).asArray(rt);
        int32_t period = (int32_t)args[1].asNumber();

        auto closes_vec = jsArrayToVector(rt, closesArr);
        
        DoubleArrayResult cres = chart_calculate_ema(
          closes_vec.data(),
          closes_vec.size(),
          period
        );

        if (cres.error != CHART_OK) {
          throw JSError(rt, cres.message ? cres.message : "Unknown error");
        }

        Array jsResult(rt, cres.length);
        for (size_t i = 0; i < cres.length; ++i) {
          jsResult.setValueAtIndex(rt, i, Value(cres.data[i]));
        }
        
        chart_free_double_array_result(&cres);
        return jsResult;
      }
    )
  );
}

// ============================================================================
// JSI FUNCTION: calculateMACD
// ============================================================================
void installCalculateMACD(Runtime& rt, Object& module) {
  module.setProperty(
    rt,
    "calculateMACD",
    Function::createFromHostFunction(
      rt,
      PropNameID::forAscii(rt, "calculateMACD"),
      4,  // closes[], fast, slow, signal
      [](Runtime& rt, const Value& thisVal, const Value* args, size_t count) -> Value {
        if (count < 4) {
          throw JSError(rt, "calculateMACD requires 4 arguments");
        }

        Array closesArr = args[0].asObject(rt).asArray(rt);
        int32_t fast = (int32_t)args[1].asNumber();
        int32_t slow = (int32_t)args[2].asNumber();
        int32_t signal = (int32_t)args[3].asNumber();

        auto closes_vec = jsArrayToVector(rt, closesArr);
        
        MACDResult cres = chart_calculate_macd(
          closes_vec.data(),
          closes_vec.size(),
          fast, slow, signal
        );

        if (cres.error != CHART_OK) {
          throw JSError(rt, cres.message ? cres.message : "Unknown error");
        }

        // Return object: { macd: [...], signal: [...], histogram: [...] }
        Object jsResult(rt);
        
        Array macdArr(rt, cres.length);
        for (size_t i = 0; i < cres.length; ++i) {
          macdArr.setValueAtIndex(rt, i, Value(cres.macd[i]));
        }
        jsResult.setProperty(rt, "macd", macdArr);

        Array signalArr(rt, cres.length);
        for (size_t i = 0; i < cres.length; ++i) {
          signalArr.setValueAtIndex(rt, i, Value(cres.signal[i]));
        }
        jsResult.setProperty(rt, "signal", signalArr);

        Array histArr(rt, cres.length);
        for (size_t i = 0; i < cres.length; ++i) {
          histArr.setValueAtIndex(rt, i, Value(cres.histogram[i]));
        }
        jsResult.setProperty(rt, "histogram", histArr);

        chart_free_macd_result(&cres);
        return jsResult;
      }
    )
  );
}

// ============================================================================
// JSI FUNCTION: calculateRSI
// ============================================================================
void installCalculateRSI(Runtime& rt, Object& module) {
  module.setProperty(
    rt,
    "calculateRSI",
    Function::createFromHostFunction(
      rt,
      PropNameID::forAscii(rt, "calculateRSI"),
      2,
      [](Runtime& rt, const Value& thisVal, const Value* args, size_t count) -> Value {
        if (count < 2) {
          throw JSError(rt, "calculateRSI requires 2 arguments: closes[], period");
        }

        Array closesArr = args[0].asObject(rt).asArray(rt);
        int32_t period = (int32_t)args[1].asNumber();

        auto closes_vec = jsArrayToVector(rt, closesArr);
        
        DoubleArrayResult cres = chart_calculate_rsi(
          closes_vec.data(),
          closes_vec.size(),
          period
        );

        if (cres.error != CHART_OK) {
          throw JSError(rt, cres.message ? cres.message : "Unknown error");
        }

        Array jsResult(rt, cres.length);
        for (size_t i = 0; i < cres.length; ++i) {
          jsResult.setValueAtIndex(rt, i, Value(cres.data[i]));
        }
        
        chart_free_double_array_result(&cres);
        return jsResult;
      }
    )
  );
}

// ============================================================================
// JSI FUNCTION: calculateKDJ
// ============================================================================
void installCalculateKDJ(Runtime& rt, Object& module) {
  module.setProperty(
    rt,
    "calculateKDJ",
    Function::createFromHostFunction(
      rt,
      PropNameID::forAscii(rt, "calculateKDJ"),
      6,  // highs[], lows[], closes[], n, m1, m2
      [](Runtime& rt, const Value& thisVal, const Value* args, size_t count) -> Value {
        if (count < 6) {
          throw JSError(rt, "calculateKDJ requires 6 arguments");
        }

        Array highsArr = args[0].asObject(rt).asArray(rt);
        Array lowsArr = args[1].asObject(rt).asArray(rt);
        Array closesArr = args[2].asObject(rt).asArray(rt);
        int32_t n = (int32_t)args[3].asNumber();
        int32_t m1 = (int32_t)args[4].asNumber();
        int32_t m2 = (int32_t)args[5].asNumber();

        auto highs_vec = jsArrayToVector(rt, highsArr);
        auto lows_vec = jsArrayToVector(rt, lowsArr);
        auto closes_vec = jsArrayToVector(rt, closesArr);
        
        KDJResult cres = chart_calculate_kdj(
          highs_vec.data(),
          lows_vec.data(),
          closes_vec.data(),
          closes_vec.size(),
          n, m1, m2
        );

        if (cres.error != CHART_OK) {
          throw JSError(rt, cres.message ? cres.message : "Unknown error");
        }

        Object jsResult(rt);
        
        Array kArr(rt, cres.length);
        for (size_t i = 0; i < cres.length; ++i) {
          kArr.setValueAtIndex(rt, i, Value(cres.k[i]));
        }
        jsResult.setProperty(rt, "k", kArr);

        Array dArr(rt, cres.length);
        for (size_t i = 0; i < cres.length; ++i) {
          dArr.setValueAtIndex(rt, i, Value(cres.d[i]));
        }
        jsResult.setProperty(rt, "d", dArr);

        Array jArr(rt, cres.length);
        for (size_t i = 0; i < cres.length; ++i) {
          jArr.setValueAtIndex(rt, i, Value(cres.j[i]));
        }
        jsResult.setProperty(rt, "j", jArr);

        chart_free_kdj_result(&cres);
        return jsResult;
      }
    )
  );
}

// ============================================================================
// JSI FUNCTION: calculateBOLL
// ============================================================================
void installCalculateBOLL(Runtime& rt, Object& module) {
  module.setProperty(
    rt,
    "calculateBOLL",
    Function::createFromHostFunction(
      rt,
      PropNameID::forAscii(rt, "calculateBOLL"),
      3,  // closes[], period, k
      [](Runtime& rt, const Value& thisVal, const Value* args, size_t count) -> Value {
        if (count < 3) {
          throw JSError(rt, "calculateBOLL requires 3 arguments: closes[], period, k");
        }

        Array closesArr = args[0].asObject(rt).asArray(rt);
        int32_t period = (int32_t)args[1].asNumber();
        double k = args[2].asNumber();

        auto closes_vec = jsArrayToVector(rt, closesArr);
        
        BOLLResult cres = chart_calculate_boll(
          closes_vec.data(),
          closes_vec.size(),
          period,
          k
        );

        if (cres.error != CHART_OK) {
          throw JSError(rt, cres.message ? cres.message : "Unknown error");
        }

        Object jsResult(rt);
        
        Array upperArr(rt, cres.length);
        for (size_t i = 0; i < cres.length; ++i) {
          upperArr.setValueAtIndex(rt, i, Value(cres.upper[i]));
        }
        jsResult.setProperty(rt, "upper", upperArr);

        Array midArr(rt, cres.length);
        for (size_t i = 0; i < cres.length; ++i) {
          midArr.setValueAtIndex(rt, i, Value(cres.middle[i]));
        }
        jsResult.setProperty(rt, "middle", midArr);

        Array lowerArr(rt, cres.length);
        for (size_t i = 0; i < cres.length; ++i) {
          lowerArr.setValueAtIndex(rt, i, Value(cres.lower[i]));
        }
        jsResult.setProperty(rt, "lower", lowerArr);

        chart_free_boll_result(&cres);
        return jsResult;
      }
    )
  );
}

// ============================================================================
// JSI FUNCTION: calculateDMI
// ============================================================================
void installCalculateDMI(Runtime& rt, Object& module) {
  module.setProperty(
    rt,
    "calculateDMI",
    Function::createFromHostFunction(
      rt,
      PropNameID::forAscii(rt, "calculateDMI"),
      5,  // opens[], highs[], lows[], closes[], period
      [](Runtime& rt, const Value& thisVal, const Value* args, size_t count) -> Value {
        if (count < 5) {
          throw JSError(rt, "calculateDMI requires 5 arguments");
        }

        Array opensArr = args[0].asObject(rt).asArray(rt);
        Array highsArr = args[1].asObject(rt).asArray(rt);
        Array lowsArr = args[2].asObject(rt).asArray(rt);
        Array closesArr = args[3].asObject(rt).asArray(rt);
        int32_t period = (int32_t)args[4].asNumber();

        auto opens_vec = jsArrayToVector(rt, opensArr);
        auto highs_vec = jsArrayToVector(rt, highsArr);
        auto lows_vec = jsArrayToVector(rt, lowsArr);
        auto closes_vec = jsArrayToVector(rt, closesArr);

        // Build Candle array
        std::vector<Candle> candles_c;
        for (size_t i = 0; i < opens_vec.size(); ++i) {
          Candle c;
          c.open = opens_vec[i];
          c.high = highs_vec[i];
          c.low = lows_vec[i];
          c.close = closes_vec[i];
          candles_c.push_back(c);
        }
        
        DMIResult cres = chart_calculate_dmi(
          candles_c.data(),
          candles_c.size(),
          period
        );

        if (cres.error != CHART_OK) {
          throw JSError(rt, cres.message ? cres.message : "Unknown error");
        }

        Object jsResult(rt);
        
        Array pdiArr(rt, cres.length);
        for (size_t i = 0; i < cres.length; ++i) {
          pdiArr.setValueAtIndex(rt, i, Value(cres.pdi[i]));
        }
        jsResult.setProperty(rt, "pdi", pdiArr);

        Array mdiArr(rt, cres.length);
        for (size_t i = 0; i < cres.length; ++i) {
          mdiArr.setValueAtIndex(rt, i, Value(cres.mdi[i]));
        }
        jsResult.setProperty(rt, "mdi", mdiArr);

        Array adxArr(rt, cres.length);
        for (size_t i = 0; i < cres.length; ++i) {
          adxArr.setValueAtIndex(rt, i, Value(cres.adx[i]));
        }
        jsResult.setProperty(rt, "adx", adxArr);

        Array adxrArr(rt, cres.length);
        for (size_t i = 0; i < cres.length; ++i) {
          adxrArr.setValueAtIndex(rt, i, Value(cres.adxr[i]));
        }
        jsResult.setProperty(rt, "adxr", adxrArr);

        chart_free_dmi_result(&cres);
        return jsResult;
      }
    )
  );
}

// ============================================================================
// MAIN INSTALLATION FUNCTION
// ============================================================================

void installChartLibrary(jsi::Runtime& rt) {
  auto module = Object(rt);

  installCalculateMA(rt, module);
  installCalculateEMA(rt, module);
  installCalculateMACD(rt, module);
  installCalculateRSI(rt, module);
  installCalculateKDJ(rt, module);
  installCalculateBOLL(rt, module);
  installCalculateDMI(rt, module);

  rt.global().setProperty(rt, "ChartLibrary", module);
}
```

---

## 5. TypeScript Types (cho React Native JS Layer)

### **File: bindings/react-native/index.ts**

```typescript
// ============================================================================
// 📄 bindings/react-native/index.ts
// Mục đích: TypeScript types & exports cho React Native
// ============================================================================

declare const ChartLibrary: {
  calculateMA(closes: number[], period: number): number[];
  calculateEMA(closes: number[], period: number): number[];
  
  calculateMACD(
    closes: number[],
    fast: number,
    slow: number,
    signal: number
  ): {
    macd: number[];
    signal: number[];
    histogram: number[];
  };
  
  calculateRSI(closes: number[], period: number): number[];
  
  calculateKDJ(
    highs: number[],
    lows: number[],
    closes: number[],
    n: number,
    m1: number,
    m2: number
  ): {
    k: number[];
    d: number[];
    j: number[];
  };
  
  calculateBOLL(
    closes: number[],
    period: number,
    k: number
  ): {
    upper: number[];
    middle: number[];
    lower: number[];
  };
  
  calculateDMI(
    opens: number[],
    highs: number[],
    lows: number[],
    closes: number[],
    period: number
  ): {
    pdi: number[];
    mdi: number[];
    adx: number[];
    adxr: number[];
  };
};

export default ChartLibrary;

// Usage in React Native:
// import ChartLibrary from '@chart/react-native'
// const ma = ChartLibrary.calculateMA([10, 11, 12, 13], 2);
// const macd = ChartLibrary.calculateMACD(closes, 12, 26, 9);
```

---

## 6. CMakeLists.txt Update (cho JSI)

```cmake
# Add to CMakeLists.txt

# ============= C API LIBRARY =============
add_library(chart_c_api STATIC
  core/c_api/chart_api.cpp
)

target_link_libraries(chart_c_api PUBLIC chart_core)

# ============= REACT NATIVE JSI BINDINGS =============
# Requires: @react-native-community/jsi, react-native
find_package(ReactNative REQUIRED)

add_library(chart_jsi SHARED
  bindings/react-native/jsi_bindings.cpp
)

target_link_libraries(chart_jsi PUBLIC
  ReactNative::jsi
  chart_c_api
)

target_include_directories(chart_jsi PUBLIC
  ${ReactNative_INCLUDE_DIR}
)
```

---

## 7. Summary: BƯỚC 5 Done ✅

**Bạn đã tạo:**
1. ✅ C API header (chart_api.h) - C language interface
2. ✅ C API implementation (chart_api.cpp) - Wrapper functions
3. ✅ JSI Bindings (jsi_bindings.cpp) - React Native bridge
4. ✅ TypeScript types (index.ts) - Type safety cho JS
5. ✅ CMake configuration

**Architecture:**

```
┌─────────────────┐
│ React Native JS │
│  ChartLibrary   │
└────────┬────────┘
         │ JSI call
┌────────▼────────┐
│  JSI Bindings   │
│  C++ → JS conv  │
└────────┬────────┘
         │ Call C API
┌────────▼────────┐
│   C API Layer   │
│  chart_api.cpp  │
└────────┬────────┘
         │ Call C++
┌────────▼────────┐
│  C++ Indicators │
│  chart_core lib │
└─────────────────┘
```

**Next: BƯỚC 6 sẽ là "React Native Integration & Usage Example"**

---
