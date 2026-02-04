# 📚 BƯỚC 2: Implement First C++ Indicator (Moving Average)

---

## 🎯 Mục Tiêu Bước 2

Tạo indicator **Moving Average (MA)** đầu tiên để hiểu rõ:
- ✅ Cách tạo header file (.h)
- ✅ Cách tạo implementation file (.cpp)
- ✅ Cách write unit tests
- ✅ Cách compile & test

Sau bước này, bạn sẽ có mô hình để implement 18 indicators còn lại.

---

## 2.1 Tạo Header File cho Indicators

### **File: core/indicators/indicators.h**

```cpp
// ============================================================================
// 📄 core/indicators/indicators.h
// Mục đích: Khai báo tất cả indicator functions
// ============================================================================

#ifndef INDICATORS_H
#define INDICATORS_H

#include <vector>
#include "../common/types.h"

namespace chart {
  namespace indicators {
    
    // ========== MOVING AVERAGE (MA) ==========
    // Tính toán Simple Moving Average
    // 
    // Input:
    //   - closes: vector<double> - Giá đóng cửa [10.5, 11.2, 10.8, ...]
    //   - period: int - Khoảng thời gian (e.g., 5, 10, 20)
    //
    // Output:
    //   - vector<double> - Giá trị MA [NaN, NaN, NaN, NaN, 10.94, ...]
    //                     (NaN = không đủ dữ liệu)
    //
    // Example:
    //   auto closes = {10, 11, 12, 11, 10, 11, 12, 13};
    //   auto ma = calculateMA(closes, 3);
    //   // Result: [NaN, NaN, 11, 11.33, 11, 10.67, 11, 12]
    //                (needs 3 candles minimum)
    
    std::vector<double> calculateMA(
      const std::vector<double>& closes,
      int period
    );
    
    
    // ========== EXPONENTIAL MOVING AVERAGE (EMA) ==========
    // Weighted moving average - gives more weight to recent data
    //
    // Formula:
    //   EMA = (Price - EMA_prev) * k + EMA_prev
    //   where k = 2 / (period + 1)
    //
    // Input:
    //   - closes: vector<double>
    //   - period: int (e.g., 12, 26)
    //
    // Output:
    //   - vector<double>
    
    std::vector<double> calculateEMA(
      const std::vector<double>& closes,
      int period
    );
    
    
    // ========== WEIGHTED MOVING AVERAGE (WMA) ==========
    // Each data point weighted by position (recent = more weight)
    //
    // Formula:
    //   WMA = (P1*1 + P2*2 + ... + Pn*n) / (1+2+...+n)
    
    std::vector<double> calculateWMA(
      const std::vector<double>& closes,
      int period
    );
    
    
  } // namespace indicators
} // namespace chart

#endif // INDICATORS_H
```

### **Penjelasan:**

```
Header file berisi:
1. Include guards (#ifndef, #define, #endif)
   └─ Mencegah multiple inclusions

2. Dependencies (#include)
   ├─ <vector> - untuk std::vector
   └─ "../common/types.h" - untuk custom types

3. Namespace
   └─ chart::indicators untuk organized code

4. Function declarations
   ├─ calculateMA()
   ├─ calculateEMA()
   └─ calculateWMA()

5. Documentation
   ├─ Purpose
   ├─ Input parameters
   ├─ Output description
   └─ Usage example
```

---

## 2.2 Tạo Types Header File

### **File: core/common/types.h**

```cpp
// ============================================================================
// 📄 core/common/types.h
// Mục đích: Định nghĩa các common types
// ============================================================================

#ifndef TYPES_H
#define TYPES_H

#include <vector>
#include <cmath>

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
```

---

## 2.3 Tạo Implementation File cho MA

### **File: core/indicators/ma.cpp**

```cpp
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
```

### **Penjelasan Code:**

```
Structure:
1. Include header & dependencies
2. Use namespace chart::indicators
3. For each function:
   a. VALIDATE INPUT
      ├─ Check not empty
      ├─ Check period valid
      └─ Check data sufficient
      
   b. INITIALIZE RESULT
      ├─ Pre-allocate memory
      └─ Reserve space
      
   c. HANDLE INSUFFICIENT DATA
      ├─ Fill first (period-1) with NaN
      └─ NaN = "Not a Number" (invalid calculation)
      
   d. CALCULATE VALUES
      └─ Loop from position (period-1) onwards
      
   e. RETURN RESULT
      └─ Return filled vector

Key points:
• NaN values represent "not enough data yet"
• Pre-allocate memory with reserve() for performance
• Comments explain every step
• Error handling with std::invalid_argument
```

---

## 2.4 Tạo Unit Tests

### **File: tests/indicators_test.cpp**

```cpp
// ============================================================================
// 📄 tests/indicators_test.cpp
// Mục đích: Test các indicator implementations
// ============================================================================

#include <cassert>
#include <cmath>
#include <iostream>
#include "../core/indicators/indicators.h"

using namespace chart::indicators;

// ============================================================================
// TEST 1: Moving Average with Simple Data
// ============================================================================
void test_ma_simple() {
  std::cout << "Test 1: MA with simple data..." << std::endl;
  
  // Input: [10, 11, 12, 11, 10]
  // MA(3) should be: [NaN, NaN, 11, 11.33, 11]
  
  std::vector<double> closes = {10, 11, 12, 11, 10};
  auto result = calculateMA(closes, 3);
  
  // Check size
  assert(result.size() == 5);
  
  // Check NaN for first two values
  assert(std::isnan(result[0]));
  assert(std::isnan(result[1]));
  
  // Check actual MA values
  // result[2] = (10 + 11 + 12) / 3 = 11.0
  assert(std::abs(result[2] - 11.0) < 0.001);
  
  // result[3] = (11 + 12 + 11) / 3 = 11.333...
  assert(std::abs(result[3] - 11.333) < 0.001);
  
  // result[4] = (12 + 11 + 10) / 3 = 11.0
  assert(std::abs(result[4] - 11.0) < 0.001);
  
  std::cout << "  ✓ PASSED" << std::endl;
}

// ============================================================================
// TEST 2: Moving Average with Real Data
// ============================================================================
void test_ma_real_data() {
  std::cout << "Test 2: MA with realistic stock prices..." << std::endl;
  
  // Real-ish stock prices
  std::vector<double> closes = {
    100.0, 100.5, 101.0, 100.8, 100.2,
    100.5, 101.2, 101.5, 101.0, 100.9
  };
  
  auto ma5 = calculateMA(closes, 5);
  auto ma10 = calculateMA(closes, 10);
  
  // Check sizes
  assert(ma5.size() == closes.size());
  assert(ma10.size() == closes.size());
  
  // Check NaN counts
  // ma5 should have 4 NaN values (period - 1)
  int nan_count_ma5 = 0;
  for (int i = 0; i < 4; i++) {
    if (std::isnan(ma5[i])) nan_count_ma5++;
  }
  assert(nan_count_ma5 == 4);
  
  // ma10 should have 9 NaN values
  int nan_count_ma10 = 0;
  for (int i = 0; i < 9; i++) {
    if (std::isnan(ma10[i])) nan_count_ma10++;
  }
  assert(nan_count_ma10 == 9);
  
  // Last value of MA5 should be average of last 5 prices
  // [101.0, 100.9, 101.5, 101.2, 100.5] - wait, reverse order
  // Actually index 5-9: [100.5, 101.2, 101.5, 101.0, 100.9]
  double expected_ma5_last = (100.5 + 101.2 + 101.5 + 101.0 + 100.9) / 5;
  assert(std::abs(ma5[9] - expected_ma5_last) < 0.001);
  
  std::cout << "  ✓ PASSED" << std::endl;
}

// ============================================================================
// TEST 3: EMA should differ from MA
// ============================================================================
void test_ema_vs_ma() {
  std::cout << "Test 3: EMA vs MA difference..." << std::endl;
  
  std::vector<double> closes = {
    10, 12, 11, 13, 14, 12, 15, 14, 13, 16
  };
  
  auto ma = calculateMA(closes, 5);
  auto ema = calculateEMA(closes, 5);
  
  // Both should have same size
  assert(ma.size() == ema.size());
  
  // Both should have 4 NaN at start
  for (int i = 0; i < 4; i++) {
    assert(std::isnan(ma[i]));
    assert(std::isnan(ema[i]));
  }
  
  // EMA and MA should differ (EMA responds faster to recent changes)
  // At position 9 (last value), they should be different
  if (!std::isnan(ma[9]) && !std::isnan(ema[9])) {
    assert(std::abs(ma[9] - ema[9]) > 0.0001);  // They should differ
  }
  
  std::cout << "  ✓ PASSED" << std::endl;
}

// ============================================================================
// TEST 4: Error Handling
// ============================================================================
void test_error_handling() {
  std::cout << "Test 4: Error handling..." << std::endl;
  
  std::vector<double> closes = {10, 11, 12};
  
  // Test 1: Period larger than data size
  try {
    auto result = calculateMA(closes, 100);
    assert(false);  // Should throw
  } catch (const std::invalid_argument& e) {
    std::cout << "  ✓ Caught expected error: " << e.what() << std::endl;
  }
  
  // Test 2: Period = 0
  try {
    auto result = calculateMA(closes, 0);
    assert(false);  // Should throw
  } catch (const std::invalid_argument& e) {
    std::cout << "  ✓ Caught expected error: " << e.what() << std::endl;
  }
  
  // Test 3: Empty data
  std::vector<double> empty;
  auto result = calculateMA(empty, 5);
  assert(result.empty());  // Should return empty vector
  std::cout << "  ✓ Empty data handled correctly" << std::endl;
  
  std::cout << "  ✓ PASSED" << std::endl;
}

// ============================================================================
// MAIN TEST RUNNER
// ============================================================================
int main() {
  std::cout << "\n=== RUNNING INDICATOR TESTS ===" << std::endl;
  
  try {
    test_ma_simple();
    test_ma_real_data();
    test_ema_vs_ma();
    test_error_handling();
    
    std::cout << "\n=== ALL TESTS PASSED ✓ ===" << std::endl;
    return 0;
  } catch (const std::exception& e) {
    std::cout << "\n❌ TEST FAILED: " << e.what() << std::endl;
    return 1;
  }
}
```

---

## 2.5 Compile & Test

### **Building:**

```bash
# Step 1: Create build directory
mkdir build
cd build

# Step 2: Run CMake
cmake ..

# Step 3: Build
cmake --build . --config Release

# Step 4: Run tests
./chart_tests

# Expected output:
# === RUNNING INDICATOR TESTS ===
# Test 1: MA with simple data...
#   ✓ PASSED
# Test 2: MA with realistic stock prices...
#   ✓ PASSED
# Test 3: EMA vs MA difference...
#   ✓ PASSED
# Test 4: Error handling...
#   ✓ Caught expected error: Period must be >= 1
#   ✓ Caught expected error: Period must be >= 1
#   ✓ Empty data handled correctly
#   ✓ PASSED
# === ALL TESTS PASSED ✓ ===
```

---

## 2.6 Summary: BƯỚC 2 Done ✅

**Bạn đã tạo:**
1. ✅ Header file (indicators.h) với function declarations
2. ✅ Types file (types.h) với data structures
3. ✅ Implementation file (ma.cpp) với 3 MA functions
4. ✅ Unit tests (indicators_test.cpp)
5. ✅ Compiled & tested successfully

**Key Concepts Learned:**
- ✅ Header vs Implementation pattern
- ✅ Input validation
- ✅ Handling insufficient data (NaN)
- ✅ Error handling with exceptions
- ✅ Unit testing in C++
- ✅ Build process with CMake

**Next: BƯỚC 3 sẽ là "Add 5 More Indicators (MACD, RSI, KDJ, BOLL, DMI)"**

---

