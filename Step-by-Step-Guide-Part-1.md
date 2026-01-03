# 📚 Hướng Dẫn Chi Tiết Xây Dựng Chart Library Cross-Platform (C++ Core)

---

## 🎯 MỤC TIÊU TỔNG QUÁT

Bạn sẽ có một thư viện chart:
- ✅ Cốc C++ (core logic - indicator calculations)
- ✅ Bindings cho 4 nền tảng (React Native, Flutter, Android, iOS)
- ✅ 19+ technical indicators
- ✅ 60 FPS performance
- ✅ Support 10,000+ candles
- ✅ Developers có thể cài vào project của họ như một package

---

# 📍 BƯỚC 1: PROJECT SETUP & ARCHITECTURE DESIGN

## 1.1 Tạo Folder Structure

**Mục đích:** Tổ chức project rõ ràng từ lúc bắt đầu

```bash
# Bước 1: Tạo root folder
mkdir chart-library
cd chart-library

# Bước 2: Tạo các thư mục chính
mkdir -p core/{indicators,math,data,common}
mkdir -p bindings/{react-native,flutter,android,ios}
mkdir -p tests
mkdir -p docs
mkdir -p examples

# Bước 3: Tạo các file cấu hình chính
touch CMakeLists.txt
touch .gitignore
touch README.md

# Kết quả:
# chart-library/
# ├── core/
# │   ├── indicators/        ← Tất cả indicator calculations
# │   ├── math/              ← Vector, Matrix, Math operations
# │   ├── data/              ← Data structures (Candle, Series)
# │   └── common/            ← Types, Constants, Config
# ├── bindings/
# │   ├── react-native/      ← JSI bridge cho RN
# │   ├── flutter/           ← FFI bridge cho Flutter
# │   ├── android/           ← JNI wrapper cho Android
# │   └── ios/               ← Objective-C/Swift bridge cho iOS
# ├── tests/                 ← Unit tests & benchmarks
# ├── docs/                  ← Documentation
# ├── examples/              ← Example apps
# ├── CMakeLists.txt         ← Master build configuration
# └── README.md
```

---

## 1.2 Hiểu C++ Project Structure

### **Giải Thích Các Thư Mục:**

```
┌──────────────────────────────────────────────────────────┐
│ 📁 core/indicators/                                      │
├──────────────────────────────────────────────────────────┤
│ Nơi chứa tất cả indicator calculations                  │
│                                                          │
│ indicators.h ..................... Header file           │
│   ├── #ifndef INDICATORS_H                              │
│   ├── #define INDICATORS_H                              │
│   ├── namespace chart::indicators { ... }               │
│   ├── calculateMA()          ← Function declaration     │
│   ├── calculateMACD()        ← Function declaration     │
│   ├── calculateRSI()         ← Function declaration     │
│   └── ... 16+ more functions                            │
│   └── }                                                  │
│   └── #endif                                            │
│                                                          │
│ ma.cpp ........................... Implementation      │
│   ├── #include "indicators.h"                           │
│   └── std::vector<double> calculateMA(...) { ... }      │
│                                                          │
│ macd.cpp ......................... Implementation      │
│   └── MAACDResult calculateMACD(...) { ... }            │
│                                                          │
│ rsi.cpp, kdj.cpp, ... [15+ more indicators]             │
│                                                          │
│ Lợi ích:                                                │
│ ✅ Tách biệt logic các indicator                        │
│ ✅ Dễ test từng indicator riêng biệt                    │
│ ✅ Dễ add thêm indicator mới                            │
│ ✅ Performance tối ưu (each compiled separately)        │
└──────────────────────────────────────────────────────────┘
```

```
┌──────────────────────────────────────────────────────────┐
│ 📁 core/math/                                            │
├──────────────────────────────────────────────────────────┤
│ Nơi chứa các math utilities                             │
│                                                          │
│ vector.h ......................... Vector operations    │
│   ├── class Vector { ... }                              │
│   ├── dot product                                       │
│   ├── cross product                                     │
│   └── magnitude calculations                            │
│                                                          │
│ statistics.h ..................... Statistical functions│
│   ├── mean()           ← Average                        │
│   ├── stdDev()         ← Standard deviation             │
│   ├── percentile()     ← Percentile calculations        │
│   └── sma()            ← Simple Moving Average          │
│                                                          │
│ interpolation.h .................. Scale calculations   │
│   ├── linearInterpolate()   ← Y = mX + B               │
│   ├── scaleToScreen()       ← Convert price → pixel    │
│   └── screenToPrice()       ← Convert pixel → price    │
│                                                          │
│ Lợi ích:                                                │
│ ✅ Reusable across all indicators                       │
│ ✅ Optimized mathematical operations                    │
│ ✅ Type-safe implementations                            │
│ ✅ Easy to test                                         │
└──────────────────────────────────────────────────────────┘
```

```
┌──────────────────────────────────────────────────────────┐
│ 📁 core/data/                                            │
├──────────────────────────────────────────────────────────┤
│ Nơi chứa data structures                                │
│                                                          │
│ candle.h ......................... Candle structure     │
│   ├── struct Candle {                                  │
│   │   ├── double open;        ← Open price             │
│   │   ├── double high;        ← High price             │
│   │   ├── double low;         ← Low price              │
│   │   ├── double close;       ← Close price            │
│   │   ├── double volume;      ← Volume                 │
│   │   ├── long timestamp;     ← Unix timestamp         │
│   │   └── double amount;      ← Optional: price*volume │
│   └── }                                                  │
│                                                          │
│ series.h ......................... Time series manager  │
│   ├── class Series<T> {                                │
│   │   ├── std::vector<T> data                          │
│   │   ├── push_back()                                  │
│   │   ├── operator[]()                                 │
│   │   ├── size()                                       │
│   │   └── subSeries(start, end)                        │
│   └── }                                                  │
│                                                          │
│ window.h ......................... Viewport windowing   │
│   ├── struct Window {                                  │
│   │   ├── int start;   ← Start index (visible data)   │
│   │   ├── int end;     ← End index (visible data)      │
│   │   └── int count;   ← Number of visible candles    │
│   └── }                                                  │
│                                                          │
│ Lợi ích:                                                │
│ ✅ Type-safe data handling                              │
│ ✅ Efficient memory usage                               │
│ ✅ Viewport optimization (only render visible)          │
│ ✅ Easy serialization                                   │
└──────────────────────────────────────────────────────────┘
```

```
┌──────────────────────────────────────────────────────────┐
│ 📁 core/common/                                          │
├──────────────────────────────────────────────────────────┤
│ Nơi chứa types & constants chung                        │
│                                                          │
│ types.h .......................... Common types        │
│   ├── using Price = double;                            │
│   ├── using Volume = double;                           │
│   ├── using Timestamp = long;                          │
│   ├── enum TimeFrame { M1, M5, M15, H1, D1, ... }      │
│   ├── enum IndicatorType { MA, MACD, RSI, ... }        │
│   └── struct IndicatorConfig { ... }                   │
│                                                          │
│ constants.h ...................... Constants           │
│   ├── constexpr double PI = 3.14159...;               │
│   ├── constexpr int MIN_CANDLES = 10;                 │
│   ├── constexpr int MAX_PERIOD = 500;                 │
│   ├── constexpr double NaN_VALUE = std::nan("");      │
│   └── // Color constants, etc                          │
│                                                          │
│ config.h ......................... Default config      │
│   ├── struct DefaultConfig {                           │
│   │   ├── static const int MA_PERIODS[];               │
│   │   ├── static const double BOLL_STD_DEV;            │
│   │   └── // All default settings                      │
│   └── }                                                  │
│                                                          │
│ Lợi ích:                                                │
│ ✅ Type safety                                          │
│ ✅ Single source of truth for constants                │
│ ✅ Easy to maintain & update                            │
│ ✅ Consistent across codebase                          │
└──────────────────────────────────────────────────────────┘
```

---

## 1.3 Data Flow Architecture

**Giải Thích cách dữ liệu chảy trong thư viện:**

```
┌─────────────────────────────────────────────────────────────┐
│                      DEVELOPER APP                         │
│  (React Native / Flutter / Android / iOS)                  │
└────────────────────┬────────────────────────────────────────┘
                     │
                     │ 1. Import Chart Library
                     │ 2. Pass data: candles[], config
                     │
┌────────────────────▼────────────────────────────────────────┐
│         PLATFORM-SPECIFIC LAYER (Native UI)                │
│  ┌─────────────────────────────────────────────────────┐   │
│  │ React Native: Skia canvas rendering                │   │
│  │ Flutter: CustomPainter rendering                   │   │
│  │ Android: Canvas rendering                          │   │
│  │ iOS: Metal/CoreGraphics rendering                  │   │
│  └──────────────────────────┬──────────────────────────┘   │
└─────────────────────────────▼────────────────────────────────┘
                     │
                     │ Call C++ functions via:
                     │ • React Native JSI
                     │ • Flutter FFI
                     │ • Android JNI
                     │ • iOS Objective-C
                     │
┌────────────────────▼────────────────────────────────────────┐
│              C++ CORE (Native Code)                        │
│  ┌──────────────────────────────────────────────────┐     │
│  │ 1. Receive: Candles array [OHLCV data]          │     │
│  │ 2. Receive: Config [which indicators to calc]   │     │
│  │ 3. Receive: Server data [optional pre-calc]     │     │
│  └──────────────────────────┬───────────────────────┘     │
│                             │                              │
│  ┌──────────────────────────▼───────────────────────┐     │
│  │ STEP 1: Data Validation                         │     │
│  │ ├─ Check candles not empty                      │     │
│  │ ├─ Check config valid                           │     │
│  │ └─ Check periods valid (5-500)                  │     │
│  └──────────────────────────┬───────────────────────┘     │
│                             │                              │
│  ┌──────────────────────────▼───────────────────────┐     │
│  │ STEP 2: Check Server Data Priority              │     │
│  │ ├─ if (serverMA exists) → use it                │     │
│  │ ├─ if (serverMACD exists) → use it              │     │
│  │ └─ else → calculate locally                     │     │
│  └──────────────────────────┬───────────────────────┘     │
│                             │                              │
│  ┌──────────────────────────▼───────────────────────┐     │
│  │ STEP 3: Calculate Indicators (if needed)        │     │
│  │ ├─ MA(5), MA(10), MA(20), MA(30)                 │     │
│  │ ├─ MACD(12, 26, 9)                              │     │
│  │ ├─ RSI(14)                                      │     │
│  │ ├─ KDJ(9, 3, 3)                                 │     │
│  │ ├─ BOLL(20, 2)                                  │     │
│  │ └─ [15+ more indicators]                        │     │
│  └──────────────────────────┬───────────────────────┘     │
│                             │                              │
│  ┌──────────────────────────▼───────────────────────┐     │
│  │ STEP 4: Prepare Result for Rendering            │     │
│  │ ├─ Filter to viewport window only               │     │
│  │ ├─ Convert to JSON/binary format                │     │
│  │ └─ Return to platform layer                     │     │
│  └──────────────────────────┬───────────────────────┘     │
└─────────────────────────────▼────────────────────────────────┘
                     │
                     │ Return: Calculated indicators
                     │ Format: {
                     │   ma: { 5: [...], 10: [...], 20: [...], 30: [...] },
                     │   macd: { macd: [...], signal: [...], hist: [...] },
                     │   rsi: [...],
                     │   kdj: { k: [...], d: [...], j: [...] },
                     │   boll: { upper: [...], mid: [...], lower: [...] },
                     │   ... more indicators
                     │ }
                     │
┌────────────────────▼────────────────────────────────────────┐
│         PLATFORM-SPECIFIC LAYER (Render)                   │
│  ├─ Receive calculated data                                │
│  ├─ Convert to screen coordinates                          │
│  ├─ Draw on canvas                                         │
│  ├─ Handle gestures (pan, zoom)                            │
│  └─ Update UI                                              │
└─────────────────────────────────────────────────────────────┘
```

---

## 1.4 Key Design Decisions

### **Decision 1: Using STL (Standard Template Library)**

```cpp
// ✅ Why STL?
#include <vector>      // Dynamic arrays
#include <array>       // Fixed-size arrays
#include <cmath>       // Math functions
#include <algorithm>   // Sort, find, etc
#include <numeric>     // Accumulate, inner_product

// Benefits:
// ✅ Optimized & tested
// ✅ Available on all platforms
// ✅ Good performance
// ✅ Familiar to C++ developers

// ❌ Avoid:
// ❌ Third-party libraries (harder to distribute)
// ❌ Custom containers (reinventing the wheel)
```

### **Decision 2: Namespace Organization**

```cpp
// Organize code in namespaces to avoid conflicts
namespace chart {
  namespace indicators {
    // All indicator functions
    std::vector<double> calculateMA(...);
    struct MACDResult { ... };
    // etc
  }
  
  namespace math {
    // Math utilities
    double mean(...);
    double stdDev(...);
    // etc
  }
  
  namespace data {
    // Data structures
    struct Candle { ... };
    class Series { ... };
    // etc
  }
  
  namespace common {
    // Types & constants
    using Price = double;
    constexpr int MAX_CANDLES = 100000;
    // etc
  }
}

// Usage:
using namespace chart::indicators;
auto result = calculateMA(closes, 20);
```

### **Decision 3: Error Handling**

```cpp
// Simple error handling strategy for C++ chart library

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

// Usage:
Result result = calculateMA(closes, period);
if (result.error == ErrorCode::OK) {
  // Use result.data
} else {
  // Handle error: result.message
}
```

---

## 1.5 Understanding C++ Header vs Implementation

### **Header Files (.h)**

```cpp
// 📄 core/indicators/indicators.h
#ifndef INDICATORS_H
#define INDICATORS_H

#include <vector>
#include <cmath>
#include "../common/types.h"

namespace chart {
  namespace indicators {
    
    // FUNCTION DECLARATION (interface)
    // This tells the compiler: "This function exists"
    std::vector<double> calculateMA(
      const std::vector<double>& closes,
      int period
    );
    
    // This tells the compiler: "These types exist"
    struct MACDResult {
      std::vector<double> macd;
      std::vector<double> signal;
      std::vector<double> histogram;
    };
    
    MACDResult calculateMACD(
      const std::vector<double>& closes,
      int fast = 12,
      int slow = 26,
      int signal = 9
    );
    
  } // namespace indicators
} // namespace chart

#endif // INDICATORS_H
```

**What is it?**
- Declares WHAT functions exist
- Declares WHAT structures/types exist
- Does NOT contain the actual code
- Header guards (#ifndef, #define, #endif) prevent multiple includes

### **Implementation Files (.cpp)**

```cpp
// 📄 core/indicators/ma.cpp
#include "indicators.h"
#include "../math/statistics.h"
#include <numeric>

namespace chart {
  namespace indicators {
    
    // FUNCTION IMPLEMENTATION (actual code)
    // This tells the compiler: "Here's HOW to do it"
    std::vector<double> calculateMA(
      const std::vector<double>& closes,
      int period
    ) {
      // Validate input
      if (closes.empty()) {
        return {};  // Return empty
      }
      if (period < 1 || period > closes.size()) {
        return {};  // Return empty
      }
      
      std::vector<double> result;
      result.reserve(closes.size());  // Pre-allocate memory
      
      // First (period - 1) candles: not enough data
      for (int i = 0; i < period - 1; i++) {
        result.push_back(std::nan(""));  // NaN = not calculated
      }
      
      // Calculate MA from position (period - 1) onwards
      for (int i = period - 1; i < closes.size(); i++) {
        // Sum last 'period' values
        double sum = 0;
        for (int j = i - period + 1; j <= i; j++) {
          sum += closes[j];
        }
        // Average
        result.push_back(sum / period);
      }
      
      return result;
    }
    
  } // namespace indicators
} // namespace chart
```

**What is it?**
- Contains the ACTUAL code
- One .cpp file per function/class (usually)
- Includes the header file (#include "indicators.h")
- Implements what was declared in header

### **Workflow**

```
┌────────────────────┐
│  indicators.h      │ ← Declares calculateMA()
│ (interface)        │
└────────┬───────────┘
         │
         │ #include "indicators.h"
         │
┌────────▼───────────┐
│  ma.cpp            │ ← Implements calculateMA()
│ (actual code)      │
└────────┬───────────┘
         │
         │ Compile
         │
┌────────▼───────────┐
│  ma.o              │ ← Compiled object file
│ (machine code)     │
└────────────────────┘
```

---

## 1.6 CMake - Build Configuration

**Mục đích:** Quản lý build process cho tất cả platforms

```cmake
# 📄 CMakeLists.txt (Master build configuration)

cmake_minimum_required(VERSION 3.16)
project(ChartLibrary)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ============= CORE LIBRARY =============
add_library(chart_core STATIC
    # Core indicators
    core/indicators/ma.cpp
    core/indicators/macd.cpp
    core/indicators/rsi.cpp
    core/indicators/kdj.cpp
    core/indicators/bollinger.cpp
    core/indicators/dmi.cpp
    # ... 15+ more indicators
    
    # Math utilities
    core/math/statistics.cpp
    core/math/interpolation.cpp
)

# Include directories
target_include_directories(chart_core PUBLIC
    core/
)

# ============= TESTS =============
enable_testing()

add_executable(chart_tests
    tests/indicators_test.cpp
    tests/math_test.cpp
)

target_link_libraries(chart_tests chart_core)

add_test(NAME IndicatorTests COMMAND chart_tests)

# ============= BINDINGS =============
if(ANDROID)
    add_library(chart_jni SHARED bindings/android/jni_bindings.cpp)
    target_link_libraries(chart_jni chart_core)
endif()

if(IOS)
    add_library(chart_ios STATIC bindings/ios/ObjC_bindings.mm)
    target_link_libraries(chart_ios chart_core)
endif()

# Build commands:
# mkdir build
# cd build
# cmake ..
# cmake --build . --config Release
```

---

## Summary: BƯỚC 1 Done ✅

**Bạn đã hiểu:**
1. ✅ Folder structure & organization
2. ✅ C++ header vs implementation pattern
3. ✅ Data flow: Developer → Platform Layer → C++ Core
4. ✅ Namespace organization
5. ✅ CMake build system basics

**Next: BƯỚC 2 sẽ là "Implement First C++ Indicator (Moving Average)"**

---

