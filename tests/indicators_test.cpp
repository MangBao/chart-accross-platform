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
// TEST 5: MACD Basic Calculation
// ============================================================================
void test_macd_basic() {
  std::cout << "Test 5: MACD basic calculation..." << std::endl;
  
  std::vector<double> closes = {
    100, 101, 102, 101, 100, 101, 102, 103, 102, 101,
    102, 103, 104, 103, 102, 103, 104, 105, 104, 103,
    104, 105, 106, 105, 104, 105, 106, 107, 106, 105
  };
  
  auto result = calculateMACD(closes, 12, 26, 9);
  
  // Check sizes
  assert(result.macd.size() == closes.size());
  assert(result.signal.size() == closes.size());
  assert(result.histogram.size() == closes.size());
  
  // Check that we have valid values at the end
  int lastIdx = closes.size() - 1;
  assert(!std::isnan(result.macd[lastIdx]));
  assert(!std::isnan(result.signal[lastIdx]));
  assert(!std::isnan(result.histogram[lastIdx]));
  
  // Histogram should be MACD - Signal
  double expectedHist = result.macd[lastIdx] - result.signal[lastIdx];
  assert(std::abs(result.histogram[lastIdx] - expectedHist) < 0.001);
  
  std::cout << "  ✓ PASSED" << std::endl;
}

// ============================================================================
// TEST 6: RSI Basic Calculation
// ============================================================================
void test_rsi_basic() {
  std::cout << "Test 6: RSI basic calculation..." << std::endl;
  
  std::vector<double> closes = {
    100, 101, 102, 101, 100, 99, 98, 99, 100, 101,
    102, 103, 102, 101, 100, 99, 98, 97, 98, 99
  };
  
  auto rsi = calculateRSI(closes, 14);
  
  // Check size
  assert(rsi.size() == closes.size());
  
  // First 14 values should be NaN
  for (int i = 0; i < 14; i++) {
    assert(std::isnan(rsi[i]));
  }
  
  // RSI should be between 0 and 100
  for (size_t i = 14; i < rsi.size(); i++) {
    if (!std::isnan(rsi[i])) {
      assert(rsi[i] >= 0.0 && rsi[i] <= 100.0);
    }
  }
  
  std::cout << "  ✓ PASSED" << std::endl;
}

// ============================================================================
// TEST 7: KDJ Basic Calculation
// ============================================================================
void test_kdj_basic() {
  std::cout << "Test 7: KDJ basic calculation..." << std::endl;
  
  std::vector<double> highs = {
    105, 106, 107, 106, 105, 104, 103, 104, 105, 106,
    107, 108, 107, 106, 105, 104, 103, 102, 103, 104
  };
  
  std::vector<double> lows = {
    95, 96, 97, 96, 95, 94, 93, 94, 95, 96,
    97, 98, 97, 96, 95, 94, 93, 92, 93, 94
  };
  
  std::vector<double> closes = {
    100, 101, 102, 101, 100, 99, 98, 99, 100, 101,
    102, 103, 102, 101, 100, 99, 98, 97, 98, 99
  };
  
  auto result = calculateKDJ(highs, lows, closes, 9, 3, 3);
  
  // Check sizes
  assert(result.k.size() == closes.size());
  assert(result.d.size() == closes.size());
  assert(result.j.size() == closes.size());
  
  // K, D, J should be between 0 and 100 (approximately, J can go outside)
  for (size_t i = 0; i < closes.size(); i++) {
    if (!std::isnan(result.k[i])) {
      assert(result.k[i] >= 0.0 && result.k[i] <= 100.0);
    }
    if (!std::isnan(result.d[i])) {
      assert(result.d[i] >= 0.0 && result.d[i] <= 100.0);
    }
  }
  
  // J = 3*K - 2*D
  for (size_t i = 0; i < closes.size(); i++) {
    if (!std::isnan(result.k[i]) && !std::isnan(result.d[i])) {
      double expectedJ = 3.0 * result.k[i] - 2.0 * result.d[i];
      assert(std::abs(result.j[i] - expectedJ) < 0.001);
    }
  }
  
  std::cout << "  ✓ PASSED" << std::endl;
}

// ============================================================================
// TEST 8: Bollinger Bands Basic Calculation
// ============================================================================
void test_bollinger_basic() {
  std::cout << "Test 8: Bollinger Bands basic calculation..." << std::endl;
  
  std::vector<double> closes = {
    100, 101, 102, 101, 100, 99, 98, 99, 100, 101,
    102, 103, 102, 101, 100, 99, 98, 97, 98, 99
  };
  
  auto result = calculateBollinger(closes, 20, 2.0);
  
  // Check sizes
  assert(result.upper.size() == closes.size());
  assert(result.mid.size() == closes.size());
  assert(result.lower.size() == closes.size());
  
  // Upper should be >= Middle >= Lower
  for (size_t i = 0; i < closes.size(); i++) {
    if (!std::isnan(result.upper[i]) && !std::isnan(result.mid[i]) && !std::isnan(result.lower[i])) {
      assert(result.upper[i] >= result.mid[i]);
      assert(result.mid[i] >= result.lower[i]);
    }
  }
  
  // Middle band should be SMA
  auto sma = calculateMA(closes, 20);
  for (size_t i = 0; i < closes.size(); i++) {
    if (!std::isnan(result.mid[i]) && !std::isnan(sma[i])) {
      assert(std::abs(result.mid[i] - sma[i]) < 0.001);
    }
  }
  
  std::cout << "  ✓ PASSED" << std::endl;
}

// ============================================================================
// TEST 9: DMI Basic Calculation
// ============================================================================
void test_dmi_basic() {
  std::cout << "Test 9: DMI basic calculation..." << std::endl;
  
  std::vector<double> highs = {
    105, 106, 107, 106, 105, 104, 103, 104, 105, 106,
    107, 108, 107, 106, 105, 104, 103, 102, 103, 104
  };
  
  std::vector<double> lows = {
    95, 96, 97, 96, 95, 94, 93, 94, 95, 96,
    97, 98, 97, 96, 95, 94, 93, 92, 93, 94
  };
  
  std::vector<double> closes = {
    100, 101, 102, 101, 100, 99, 98, 99, 100, 101,
    102, 103, 102, 101, 100, 99, 98, 97, 98, 99
  };
  
  auto result = calculateDMI(highs, lows, closes, 14);
  
  // Check sizes
  assert(result.plusDI.size() == closes.size());
  assert(result.minusDI.size() == closes.size());
  assert(result.adx.size() == closes.size());
  
  // +DI and -DI should be between 0 and 100
  for (size_t i = 0; i < closes.size(); i++) {
    if (!std::isnan(result.plusDI[i])) {
      assert(result.plusDI[i] >= 0.0 && result.plusDI[i] <= 100.0);
    }
    if (!std::isnan(result.minusDI[i])) {
      assert(result.minusDI[i] >= 0.0 && result.minusDI[i] <= 100.0);
    }
    if (!std::isnan(result.adx[i])) {
      assert(result.adx[i] >= 0.0 && result.adx[i] <= 100.0);
    }
  }
  
  std::cout << "  ✓ PASSED" << std::endl;
}

// ============================================================================
// TEST 10: OBV Basic Calculation
// ============================================================================
void test_obv_basic() {
  std::cout << "Test 10: OBV basic calculation..." << std::endl;
  
  std::vector<double> closes = {100, 101, 102, 101, 100, 99, 98, 99, 100, 101};
  std::vector<double> volumes = {1000, 2000, 1500, 1200, 1800, 1600, 1400, 1700, 1900, 2000};
  
  auto obv = calculateOBV(closes, volumes);
  
  // Check size
  assert(obv.size() == closes.size());
  
  // First value should be 0 (or first volume)
  assert(obv[0] == 0.0);
  
  // OBV should increase when price increases, decrease when price decreases
  assert(obv[1] > obv[0]);  // Price increased
  assert(obv[2] > obv[1]);  // Price increased
  assert(obv[3] < obv[2]);  // Price decreased
  
  std::cout << "  ✓ PASSED" << std::endl;
}

// ============================================================================
// TEST 11: CCI Basic Calculation
// ============================================================================
void test_cci_basic() {
  std::cout << "Test 11: CCI basic calculation..." << std::endl;
  
  std::vector<double> highs = {105, 106, 107, 106, 105, 104, 103, 104, 105, 106};
  std::vector<double> lows = {95, 96, 97, 96, 95, 94, 93, 94, 95, 96};
  std::vector<double> closes = {100, 101, 102, 101, 100, 99, 98, 99, 100, 101};
  
  auto cci = calculateCCI(highs, lows, closes, 5);
  
  // Check size
  assert(cci.size() == closes.size());
  
  // First 4 values should be NaN
  for (int i = 0; i < 4; i++) {
    assert(std::isnan(cci[i]));
  }
  
  // CCI can be positive or negative
  // Just check that we have valid values
  assert(!std::isnan(cci[4]));
  
  std::cout << "  ✓ PASSED" << std::endl;
}

// ============================================================================
// TEST 12: ATR Basic Calculation
// ============================================================================
void test_atr_basic() {
  std::cout << "Test 12: ATR basic calculation..." << std::endl;
  
  std::vector<double> highs = {105, 106, 107, 106, 105, 104, 103, 104, 105, 106};
  std::vector<double> lows = {95, 96, 97, 96, 95, 94, 93, 94, 95, 96};
  std::vector<double> closes = {100, 101, 102, 101, 100, 99, 98, 99, 100, 101};
  
  auto atr = calculateATR(highs, lows, closes, 5);
  
  // Check size
  assert(atr.size() == closes.size());
  
  // First 4 values should be NaN
  for (int i = 0; i < 4; i++) {
    assert(std::isnan(atr[i]));
  }
  
  // ATR should be positive
  for (size_t i = 4; i < atr.size(); i++) {
    if (!std::isnan(atr[i])) {
      assert(atr[i] > 0.0);
    }
  }
  
  std::cout << "  ✓ PASSED" << std::endl;
}

// ============================================================================
// TEST 13: Williams %R Basic Calculation
// ============================================================================
void test_williamsr_basic() {
  std::cout << "Test 13: Williams %R basic calculation..." << std::endl;
  
  std::vector<double> highs = {105, 106, 107, 106, 105, 104, 103, 104, 105, 106};
  std::vector<double> lows = {95, 96, 97, 96, 95, 94, 93, 94, 95, 96};
  std::vector<double> closes = {100, 101, 102, 101, 100, 99, 98, 99, 100, 101};
  
  auto williamsR = calculateWilliamsR(highs, lows, closes, 5);
  
  // Check size
  assert(williamsR.size() == closes.size());
  
  // First 4 values should be NaN
  for (int i = 0; i < 4; i++) {
    assert(std::isnan(williamsR[i]));
  }
  
  // Williams %R should be between -100 and 0
  for (size_t i = 4; i < williamsR.size(); i++) {
    if (!std::isnan(williamsR[i])) {
      assert(williamsR[i] >= -100.0 && williamsR[i] <= 0.0);
    }
  }
  
  std::cout << "  ✓ PASSED" << std::endl;
}

// ============================================================================
// TEST 14: ROC Basic Calculation
// ============================================================================
void test_roc_basic() {
  std::cout << "Test 14: ROC basic calculation..." << std::endl;
  
  std::vector<double> closes = {100, 101, 102, 101, 100, 99, 98, 99, 100, 101};
  
  auto roc = calculateROC(closes, 3);
  
  // Check size
  assert(roc.size() == closes.size());
  
  // First 3 values should be NaN
  for (int i = 0; i < 3; i++) {
    assert(std::isnan(roc[i]));
  }
  
  // ROC can be positive or negative
  // Check that we have valid values
  assert(!std::isnan(roc[3]));
  
  // ROC[3] should be ((101 - 100) / 100) * 100 = 1.0
  assert(std::abs(roc[3] - 1.0) < 0.001);
  
  std::cout << "  ✓ PASSED" << std::endl;
}

// ============================================================================
// TEST 15: MFI Basic Calculation
// ============================================================================
void test_mfi_basic() {
  std::cout << "Test 15: MFI basic calculation..." << std::endl;
  
  std::vector<double> highs = {105, 106, 107, 106, 105, 104, 103, 104, 105, 106};
  std::vector<double> lows = {95, 96, 97, 96, 95, 94, 93, 94, 95, 96};
  std::vector<double> closes = {100, 101, 102, 101, 100, 99, 98, 99, 100, 101};
  std::vector<double> volumes = {1000, 2000, 1500, 1200, 1800, 1600, 1400, 1700, 1900, 2000};
  
  auto mfi = calculateMFI(highs, lows, closes, volumes, 5);
  
  // Check size
  assert(mfi.size() == closes.size());
  
  // First 5 values should be NaN
  for (int i = 0; i < 5; i++) {
    assert(std::isnan(mfi[i]));
  }
  
  // MFI should be between 0 and 100
  for (size_t i = 5; i < mfi.size(); i++) {
    if (!std::isnan(mfi[i])) {
      assert(mfi[i] >= 0.0 && mfi[i] <= 100.0);
    }
  }
  
  std::cout << "  ✓ PASSED" << std::endl;
}

// ============================================================================
// TEST 16: SAR Basic Calculation
// ============================================================================
void test_sar_basic() {
  std::cout << "Test 16: SAR basic calculation..." << std::endl;
  
  std::vector<double> highs = {105, 106, 107, 108, 109, 108, 107, 106, 105, 104};
  std::vector<double> lows = {95, 96, 97, 98, 99, 98, 97, 96, 95, 94};
  std::vector<double> closes = {100, 101, 102, 103, 104, 103, 102, 101, 100, 99};
  
  auto sar = calculateSAR(highs, lows, closes, 0.02, 0.2);
  
  // Check size
  assert(sar.size() == closes.size());
  
  // All values should be valid (no NaN for SAR)
  for (size_t i = 0; i < sar.size(); i++) {
    assert(!std::isnan(sar[i]));
  }
  
  // SAR should be between lows and highs (approximately)
  // In uptrend: SAR should be below lows
  // In downtrend: SAR should be above highs
  // This is a simplified check
  for (size_t i = 1; i < sar.size(); i++) {
        // SAR should be a reasonable value
        assert(sar[i] > 0.0);
      }
  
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
    test_macd_basic();
    test_rsi_basic();
    test_kdj_basic();
    test_bollinger_basic();
    test_dmi_basic();
    test_obv_basic();
    test_cci_basic();
    test_atr_basic();
    test_williamsr_basic();
    test_roc_basic();
    test_mfi_basic();
    test_sar_basic();
    test_ichimoku_basic();
    test_stochastic_basic();
    test_momentum_basic();
    test_volume_ma_basic();
    test_adx_basic();
    
    std::cout << "\n=== ALL TESTS PASSED ✓ ===" << std::endl;
    return 0;
  } catch (const std::exception& e) {
    std::cout << "\n❌ TEST FAILED: " << e.what() << std::endl;
    return 1;
  }
}

// ============================================================================
// TEST 17: Ichimoku Cloud Basic Calculation
// ============================================================================
void test_ichimoku_basic() {
  std::cout << "Test 17: Ichimoku Cloud basic calculation..." << std::endl;
  
  std::vector<double> highs = {105, 106, 107, 108, 109, 108, 107, 106, 105, 104, 103, 102, 101, 100};
  std::vector<double> lows = {95, 96, 97, 98, 99, 98, 97, 96, 95, 94, 93, 92, 91, 90};
  std::vector<double> closes = {100, 101, 102, 103, 104, 103, 102, 101, 100, 99, 98, 97, 96, 95};
  
  auto result = calculateIchimoku(highs, lows, closes, 9, 26, 52);
  
  // Check sizes
  assert(result.tenkan.size() == closes.size());
  assert(result.kijun.size() == closes.size());
  assert(result.senkouA.size() == closes.size());
  assert(result.senkouB.size() == closes.size());
  assert(result.chikou.size() == closes.size());
  
  // Tenkan and Kijun should have valid values after their periods
  // (Note: with small dataset, some may be NaN, which is OK)
  
  std::cout << "  ✓ PASSED" << std::endl;
}

// ============================================================================
// TEST 18: Stochastic Basic Calculation
// ============================================================================
void test_stochastic_basic() {
  std::cout << "Test 18: Stochastic basic calculation..." << std::endl;
  
  std::vector<double> highs = {105, 106, 107, 106, 105, 104, 103, 104, 105, 106};
  std::vector<double> lows = {95, 96, 97, 96, 95, 94, 93, 94, 95, 96};
  std::vector<double> closes = {100, 101, 102, 101, 100, 99, 98, 99, 100, 101};
  
  auto result = calculateStochastic(highs, lows, closes, 5, 3);
  
  // Check sizes
  assert(result.k.size() == closes.size());
  assert(result.d.size() == closes.size());
  
  // %K should be between 0 and 100
  for (size_t i = 0; i < result.k.size(); i++) {
    if (!std::isnan(result.k[i])) {
      assert(result.k[i] >= 0.0 && result.k[i] <= 100.0);
    }
  }
  
  // %D should be between 0 and 100
  for (size_t i = 0; i < result.d.size(); i++) {
    if (!std::isnan(result.d[i])) {
      assert(result.d[i] >= 0.0 && result.d[i] <= 100.0);
    }
  }
  
  std::cout << "  ✓ PASSED" << std::endl;
}

// ============================================================================
// TEST 19: Momentum Basic Calculation
// ============================================================================
void test_momentum_basic() {
  std::cout << "Test 19: Momentum basic calculation..." << std::endl;
  
  std::vector<double> closes = {100, 101, 102, 103, 104, 103, 102, 101, 100, 99};
  
  auto momentum = calculateMomentum(closes, 3);
  
  // Check size
  assert(momentum.size() == closes.size());
  
  // First 3 values should be NaN
  for (int i = 0; i < 3; i++) {
    assert(std::isnan(momentum[i]));
  }
  
  // Momentum[3] should be closes[3] - closes[0] = 103 - 100 = 3
  assert(std::abs(momentum[3] - 3.0) < 0.001);
  
  std::cout << "  ✓ PASSED" << std::endl;
}

// ============================================================================
// TEST 20: Volume MA Basic Calculation
// ============================================================================
void test_volume_ma_basic() {
  std::cout << "Test 20: Volume MA basic calculation..." << std::endl;
  
  std::vector<double> volumes = {1000, 2000, 1500, 1200, 1800, 1600, 1400, 1700, 1900, 2000};
  
  auto vma = calculateVolumeMA(volumes, 5);
  
  // Check size
  assert(vma.size() == volumes.size());
  
  // First 4 values should be NaN
  for (int i = 0; i < 4; i++) {
    assert(std::isnan(vma[i]));
  }
  
  // Last value should be average of last 5 volumes
  double expected = (1600 + 1400 + 1700 + 1900 + 2000) / 5.0;
  assert(std::abs(vma[9] - expected) < 0.001);
  
  std::cout << "  ✓ PASSED" << std::endl;
}

// ============================================================================
// TEST 21: ADX Basic Calculation
// ============================================================================
void test_adx_basic() {
  std::cout << "Test 21: ADX basic calculation..." << std::endl;
  
  std::vector<double> highs = {105, 106, 107, 106, 105, 104, 103, 104, 105, 106};
  std::vector<double> lows = {95, 96, 97, 96, 95, 94, 93, 94, 95, 96};
  std::vector<double> closes = {100, 101, 102, 101, 100, 99, 98, 99, 100, 101};
  
  auto adx = calculateADX(highs, lows, closes, 5);
  
  // Check size
  assert(adx.size() == closes.size());
  
  // ADX should be between 0 and 100
  for (size_t i = 0; i < adx.size(); i++) {
    if (!std::isnan(adx[i])) {
      assert(adx[i] >= 0.0 && adx[i] <= 100.0);
    }
  }
  
  // ADX should match DMI's ADX
  auto dmi = calculateDMI(highs, lows, closes, 5);
  for (size_t i = 0; i < adx.size(); i++) {
    if (std::isnan(adx[i])) {
      assert(std::isnan(dmi.adx[i]));
    } else {
      assert(std::abs(adx[i] - dmi.adx[i]) < 0.001);
    }
  }
  
  std::cout << "  ✓ PASSED" << std::endl;
}

