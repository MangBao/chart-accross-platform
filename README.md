# 📊 Chart Library - Cross-Platform Stock Chart Library

Thư viện biểu đồ chứng khoán cross-platform với C++ core và bindings cho React Native, Flutter, Android, iOS.

## 🎯 Mục Tiêu

- ✅ C++ Core (indicator calculations)
- ✅ Bindings cho 4 nền tảng (React Native, Flutter, Android, iOS)
- ✅ 19+ technical indicators
- ✅ 60 FPS performance
- ✅ Support 10,000+ candles

## 📁 Cấu Trúc Project

```
chart-library/
├── core/
│   ├── indicators/        ← Tất cả indicator calculations
│   ├── math/              ← Vector, Matrix, Math operations
│   ├── data/              ← Data structures (Candle, Series)
│   └── common/            ← Types, Constants, Config
├── bindings/
│   ├── react-native/      ← JSI bridge cho RN
│   ├── flutter/           ← FFI bridge cho Flutter
│   ├── android/           ← JNI wrapper cho Android
│   └── ios/               ← Objective-C/Swift bridge cho iOS
├── tests/                 ← Unit tests & benchmarks
├── docs/                  ← Documentation
└── examples/              ← Example apps
```

## 🚀 Build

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
```

## 📚 Documentation

Xem các file hướng dẫn:
- `Step-by-Step-Guide-Part-1.md` - Project Setup & Architecture
- `Step-by-Step-Guide-Part-2.md` - Implement First Indicator (MA)

## ✅ Status

- [x] Project structure
- [x] CMake build system
- [x] Moving Average (MA, EMA, WMA)
- [x] MACD (Moving Average Convergence Divergence)
- [x] RSI (Relative Strength Index)
- [x] KDJ (Stochastic Oscillator)
- [x] Bollinger Bands (BOLL)
- [x] DMI (Directional Movement Index)
- [x] OBV (On-Balance Volume)
- [x] CCI (Commodity Channel Index)
- [x] ATR (Average True Range)
- [x] Williams %R
- [x] ROC (Rate of Change)
- [x] MFI (Money Flow Index)
- [x] SAR (Parabolic SAR)
- [x] Ichimoku Cloud
- [x] Stochastic Oscillator
- [x] Momentum
- [x] Volume MA (Volume Moving Average)
- [x] ADX (Average Directional Index - Standalone)
- [x] React Native bindings (JSI bridge) ✅
- [ ] Flutter bindings (FFI bridge) (coming soon)
- [ ] Android bindings (JNI wrapper) (coming soon)
- [ ] iOS bindings (Objective-C/Swift) (coming soon)

**Total: 20 indicators implemented** ✅ (Target: 19+ indicators - ACHIEVED!)

## 📱 React Native Usage

Xem chi tiết tại: [`bindings/react-native/README.md`](bindings/react-native/README.md)

```javascript
import ChartNative from 'chart-library-native';

// Calculate Moving Average
const closes = [100, 101, 102, 101, 100, 99, 98, 99, 100, 101];
const ma = ChartNative.calculateMA(closes, 5);

// Calculate MACD
const macd = ChartNative.calculateMACD(closes, 12, 26, 9);
console.log('MACD:', macd.macd);
console.log('Signal:', macd.signal);
console.log('Histogram:', macd.histogram);
```

