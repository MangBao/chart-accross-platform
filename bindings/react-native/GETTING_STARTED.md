# 🚀 Getting Started with chart-library-native

> High-performance technical indicators library for React Native with C++ core

## Installation

### Step 1: Install Package

```bash
npm install chart-library-native
# or
yarn add chart-library-native
```

### Step 2: Platform Setup

#### For React Native (Standard)

The library uses JSI bindings and requires native module setup:

```bash
# iOS
cd ios && pod install && cd ..

# Android - no additional steps needed
```

#### For Expo Development Build

This library **requires** Expo Development Build (custom dev client). It **cannot** work with Expo Go.

1. **Add to app.json**:

```json
{
  "expo": {
    "plugins": [["chart-library-native", {}]]
  }
}
```

2. **Build custom dev client**:

```bash
# iOS
eas build --profile development --platform ios

# Android
eas build --profile development --platform android
```

See [EXPO_SETUP.md](./EXPO_SETUP.md) for detailed guide.

---

## Quick Start (30 seconds)

### 1. Simple Moving Average

```typescript
import { useQuickMA } from "chart-library-native/src";

export const MyChart = () => {
  const closes = [100, 101, 102, 103, 102, 101, 100, 99, 98, 99];
  const ma = useQuickMA(closes); // MA20 with trend analysis

  return (
    <View>
      <Text>MA20: {ma.lastValues.current?.toFixed(2)}</Text>
      <Text>Trend: {ma.trend}</Text> {/* 'up', 'down', or 'neutral' */}
    </View>
  );
};
```

### 2. RSI with Signals

```typescript
import { useQuickRSI } from "chart-library-native/src";

export const RSIIndicator = () => {
  const closes = [100, 102, 104, 103, 101, 99, 97, 95, 93, 92];
  const rsi = useQuickRSI(closes); // RSI14

  return (
    <View>
      <Text>RSI14: {rsi.currentLevel.value?.toFixed(2)}</Text>
      <Text
        style={{
          color:
            rsi.currentLevel.level === "overbought"
              ? "red"
              : rsi.currentLevel.level === "oversold"
              ? "green"
              : "gray",
        }}
      >
        {rsi.currentLevel.level} {/* 'overbought', 'oversold', or 'neutral' */}
      </Text>
    </View>
  );
};
```

### 3. MACD with Buy/Sell Signals

```typescript
import { useQuickMACD } from "chart-library-native/src";

export const MACDChart = () => {
  const closes = [100, 101, 103, 102, 100, 99, 98, 100, 102, 104];
  const macd = useQuickMACD(closes); // MACD 12/26/9

  return (
    <View>
      <Text>MACD: {macd.currentSignal}</Text>{" "}
      {/* 'buy', 'sell', or 'neutral' */}
      <Text>
        Histogram: {macd.histogram[macd.histogram.length - 1]?.toFixed(2)}
      </Text>
    </View>
  );
};
```

---

## Two-Tier API

### Tier 1: Pre-configured (90% use cases)

Perfect for standard use cases with sensible defaults:

```typescript
import {
  useQuickMA, // MA20
  useQuickEMA, // EMA12
  useQuickMACD, // MACD 12/26/9
  useQuickRSI, // RSI14
  useQuickKDJ, // KDJ 9/3/3
  useQuickBollinger, // BOLL 20/2
  useQuickDMI, // DMI 14
} from "chart-library-native/src";

const ma = useQuickMA(closes);
const rsi = useQuickRSI(closes);
```

### Tier 2: Advanced (Full control)

For custom periods and advanced configurations:

```typescript
import { useMA, useRSI, useMACD } from "chart-library-native/src";

// Custom MA50
const ma50 = useMA(closes, { period: 50, type: "simple" });

// Custom RSI21
const rsi21 = useRSI(closes, { period: 21 });

// Custom MACD
const macd = useMACD(closes, {
  fast: 10,
  slow: 20,
  signal: 5,
});
```

---

## Complete Example

```typescript
import React from "react";
import { View, Text, StyleSheet } from "react-native";
import {
  useQuickMA,
  useQuickRSI,
  useQuickMACD,
  QuickIndicatorDisplay,
} from "chart-library-native/src";

// Sample price data
const priceData = [
  100, 101, 102, 103, 102, 101, 100, 99, 98, 99, 100, 101, 103, 105, 104, 103,
  102, 101, 100, 99,
];

export default function TradingDashboard() {
  const ma = useQuickMA(priceData);
  const rsi = useQuickRSI(priceData);
  const macd = useQuickMACD(priceData);

  return (
    <View style={styles.container}>
      <Text style={styles.title}>Trading Indicators</Text>

      {/* MA20 */}
      <QuickIndicatorDisplay
        name="MA20"
        value={ma.lastValues.current}
        previousValue={ma.lastValues.previous}
      />

      {/* RSI14 */}
      <View style={styles.indicator}>
        <Text>RSI14: {rsi.currentLevel.value?.toFixed(2)}</Text>
        <Text
          style={[
            styles.badge,
            rsi.currentLevel.level === "overbought" && styles.badgeRed,
            rsi.currentLevel.level === "oversold" && styles.badgeGreen,
          ]}
        >
          {rsi.currentLevel.level}
        </Text>
      </View>

      {/* MACD */}
      <View style={styles.indicator}>
        <Text>MACD Signal: {macd.currentSignal}</Text>
        <Text>
          Histogram: {macd.histogram[macd.histogram.length - 1]?.toFixed(4)}
        </Text>
      </View>
    </View>
  );
}

const styles = StyleSheet.create({
  container: { padding: 20 },
  title: { fontSize: 24, fontWeight: "bold", marginBottom: 20 },
  indicator: { marginVertical: 10 },
  badge: {
    marginTop: 5,
    fontSize: 12,
    fontWeight: "bold",
  },
  badgeRed: { color: "red" },
  badgeGreen: { color: "green" },
});
```

---

## What's Next?

- 📖 [API Reference](./API_REFERENCE.md) - Complete API documentation
- 💡 [Examples](./EXAMPLES.md) - More practical examples
- 🔧 [Troubleshooting](./TROUBLESHOOTING.md) - Common issues
- ⚙️ [Expo Setup](./EXPO_SETUP.md) - Expo Development Build guide

---

## Performance Tips

1. **Memoize data**: Don't recalculate on every render

```typescript
const closes = useMemo(() => marketData.map((d) => d.close), [marketData]);
const ma = useQuickMA(closes);
```

2. **Batch calculations**: Use `useMultipleIndicators` for multiple indicators

```typescript
import { useMultipleIndicators } from "chart-library-native/src";

const { ma, rsi, macd } = useMultipleIndicators(closes, {
  ma: { period: 20, type: "simple" },
  rsi: { period: 14 },
  macd: { fast: 12, slow: 26, signal: 9 },
});
```

3. **Limit data**: For real-time updates, only keep recent candles

```typescript
// Keep last 1000 candles for calculations
const recentCloses = closes.slice(-1000);
```

---

## Support

- 📧 Issues: https://github.com/yourusername/chart-across-platform/issues
- 📦 NPM: https://www.npmjs.com/package/chart-library-native
- ⭐ GitHub: https://github.com/yourusername/chart-across-platform

---

Made with ❤️ for React Native traders
