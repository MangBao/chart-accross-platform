# 💡 Examples - chart-library-native

Practical examples showing how to use chart-library-native in real applications.

---

## Example 1: Simple Price + MA Chart

Display price with moving average overlay.

```typescript
import React from "react";
import { View, Text, StyleSheet, ScrollView } from "react-native";
import { useQuickMA } from "chart-library-native/src";

const priceData = [
  100, 102, 104, 103, 101, 100, 99, 101, 103, 105, 107, 106, 105, 104, 106, 108,
  110, 109, 108, 110,
];

export default function PriceMAChart() {
  const ma20 = useQuickMA(priceData);

  return (
    <ScrollView style={styles.container}>
      <Text style={styles.title}>Price & MA20</Text>

      <View style={styles.stats}>
        <Text>Current Price: ${priceData[priceData.length - 1]}</Text>
        <Text>MA20: ${ma20.lastValues.current?.toFixed(2)}</Text>
        <Text>Trend: {ma20.trend}</Text>
      </View>

      {/* Price above MA = Bullish, below = Bearish */}
      <View
        style={[
          styles.signal,
          priceData[priceData.length - 1] > (ma20.lastValues.current || 0)
            ? styles.bullish
            : styles.bearish,
        ]}
      >
        <Text style={styles.signalText}>
          {priceData[priceData.length - 1] > (ma20.lastValues.current || 0)
            ? "📈 Bullish Signal"
            : "📉 Bearish Signal"}
        </Text>
      </View>
    </ScrollView>
  );
}

const styles = StyleSheet.create({
  container: { flex: 1, padding: 20 },
  title: { fontSize: 24, fontWeight: "bold", marginBottom: 20 },
  stats: { marginVertical: 10 },
  signal: { padding: 15, borderRadius: 8, marginTop: 20 },
  bullish: { backgroundColor: "#d4edda" },
  bearish: { backgroundColor: "#f8d7da" },
  signalText: { fontSize: 16, fontWeight: "bold", textAlign: "center" },
});
```

---

## Example 2: RSI Oscillator

RSI indicator with overbought/oversold zones.

```typescript
import React from "react";
import { View, Text, StyleSheet } from "react-native";
import { useQuickRSI } from "chart-library-native/src";

export default function RSIOscillator({ closes }: { closes: number[] }) {
  const rsi = useQuickRSI(closes);

  const rsiValue = rsi.currentLevel.value || 50;

  return (
    <View style={styles.container}>
      <Text style={styles.title}>RSI Oscillator</Text>

      {/* RSI Value */}
      <View style={styles.rsiContainer}>
        <Text style={styles.rsiValue}>{rsiValue.toFixed(2)}</Text>
        <Text
          style={[
            styles.badge,
            rsi.currentLevel.level === "overbought" && styles.overbought,
            rsi.currentLevel.level === "oversold" && styles.oversold,
          ]}
        >
          {rsi.currentLevel.level}
        </Text>
      </View>

      {/* Visual Bar */}
      <View style={styles.barContainer}>
        <View style={styles.zone70} />
        <View style={styles.zone30} />
        <View style={[styles.rsiBar, { width: `${rsiValue}%` }]} />
      </View>

      {/* Labels */}
      <View style={styles.labels}>
        <Text>0</Text>
        <Text>30</Text>
        <Text>50</Text>
        <Text>70</Text>
        <Text>100</Text>
      </View>
    </View>
  );
}

const styles = StyleSheet.create({
  container: { padding: 20 },
  title: { fontSize: 20, fontWeight: "bold", marginBottom: 15 },
  rsiContainer: { alignItems: "center", marginBottom: 20 },
  rsiValue: { fontSize: 48, fontWeight: "bold" },
  badge: {
    marginTop: 10,
    paddingHorizontal: 15,
    paddingVertical: 5,
    borderRadius: 15,
    fontWeight: "bold",
  },
  overbought: { backgroundColor: "#f8d7da", color: "#721c24" },
  oversold: { backgroundColor: "#d4edda", color: "#155724" },
  barContainer: {
    height: 30,
    backgroundColor: "#e9ecef",
    borderRadius: 15,
    position: "relative",
    overflow: "hidden",
  },
  zone70: {
    position: "absolute",
    left: "70%",
    width: 2,
    height: "100%",
    backgroundColor: "red",
  },
  zone30: {
    position: "absolute",
    left: "30%",
    width: 2,
    height: "100%",
    backgroundColor: "green",
  },
  rsiBar: {
    height: "100%",
    backgroundColor: "#007bff",
    borderRadius: 15,
  },
  labels: {
    flexDirection: "row",
    justifyContent: "space-between",
    marginTop: 5,
  },
});
```

---

## Example 3: MACD Trading Signals

MACD with histogram and trading signals.

```typescript
import React from "react";
import { View, Text, StyleSheet, FlatList } from "react-native";
import { useQuickMACD } from "chart-library-native/src";

export default function MACDChart({ closes }: { closes: number[] }) {
  const macd = useQuickMACD(closes);

  // Get last 10 histogram values for mini chart
  const histogramData = macd.histogram.slice(-10).map((value, index) => ({
    id: index.toString(),
    value: value || 0,
  }));

  return (
    <View style={styles.container}>
      <Text style={styles.title}>MACD</Text>

      {/* Current Signal */}
      <View
        style={[
          styles.signalBox,
          macd.currentSignal === "buy" && styles.buySignal,
          macd.currentSignal === "sell" && styles.sellSignal,
        ]}
      >
        <Text style={styles.signalText}>
          {macd.currentSignal === "buy"
            ? "🟢 BUY SIGNAL"
            : macd.currentSignal === "sell"
            ? "🔴 SELL SIGNAL"
            : "⚪ NEUTRAL"}
        </Text>
      </View>

      {/* Histogram Mini Chart */}
      <View style={styles.histogramContainer}>
        {histogramData.map((item) => (
          <View key={item.id} style={styles.barWrapper}>
            <View
              style={[
                styles.bar,
                { height: Math.abs(item.value) * 100 },
                item.value > 0 ? styles.positiveBar : styles.negativeBar,
              ]}
            />
          </View>
        ))}
      </View>
    </View>
  );
}

const styles = StyleSheet.create({
  container: { padding: 20 },
  title: { fontSize: 20, fontWeight: "bold", marginBottom: 15 },
  signalBox: {
    padding: 20,
    borderRadius: 10,
    marginBottom: 20,
    backgroundColor: "#e9ecef",
  },
  buySignal: { backgroundColor: "#d4edda" },
  sellSignal: { backgroundColor: "#f8d7da" },
  signalText: {
    fontSize: 18,
    fontWeight: "bold",
    textAlign: "center",
  },
  histogramContainer: {
    flexDirection: "row",
    alignItems: "center",
    height: 100,
    justifyContent: "space-around",
  },
  barWrapper: {
    flex: 1,
    alignItems: "center",
    justifyContent: "center",
  },
  bar: { width: 10, borderRadius: 5 },
  positiveBar: { backgroundColor: "#28a745" },
  negativeBar: { backgroundColor: "#dc3545" },
});
```

---

## Example 4: Multi-Indicator Dashboard

Complete trading dashboard with multiple indicators.

```typescript
import React, { useMemo } from "react";
import { View, Text, StyleSheet, ScrollView } from "react-native";
import {
  useQuickMA,
  useQuickRSI,
  useQuickMACD,
  useQuickBollinger,
  QuickIndicatorDisplay,
} from "chart-library-native/src";

interface Props {
  marketData: Array<{
    timestamp: number;
    close: number;
    high: number;
    low: number;
  }>;
}

export default function TradingDashboard({ marketData }: Props) {
  // Memoize closes array
  const closes = useMemo(() => marketData.map((d) => d.close), [marketData]);

  // Calculate indicators
  const ma20 = useQuickMA(closes);
  const ma50 = useMA(closes, { period: 50, type: "simple" });
  const rsi = useQuickRSI(closes);
  const macd = useQuickMACD(closes);
  const boll = useQuickBollinger(closes);

  // Overall signal
  const signals = [
    ma20.trend === "up" ? 1 : -1,
    rsi.currentLevel.level === "oversold"
      ? 1
      : rsi.currentLevel.level === "overbought"
      ? -1
      : 0,
    macd.currentSignal === "buy" ? 1 : macd.currentSignal === "sell" ? -1 : 0,
  ];
  const overallSignal = signals.reduce((a, b) => a + b, 0);

  return (
    <ScrollView style={styles.container}>
      <Text style={styles.title}>Trading Dashboard</Text>

      {/* Overall Signal */}
      <View
        style={[
          styles.overallSignal,
          overallSignal > 0
            ? styles.bullish
            : overallSignal < 0
            ? styles.bearish
            : styles.neutral,
        ]}
      >
        <Text style={styles.overallText}>
          {overallSignal > 0
            ? "📈 Bullish Consensus"
            : overallSignal < 0
            ? "📉 Bearish Consensus"
            : "➡️ Mixed Signals"}
        </Text>
      </View>

      {/* Indicators */}
      <View style={styles.section}>
        <Text style={styles.sectionTitle}>Moving Averages</Text>
        <QuickIndicatorDisplay
          name="MA20"
          value={ma20.lastValues.current}
          previousValue={ma20.lastValues.previous}
        />
        <QuickIndicatorDisplay
          name="MA50"
          value={ma50.data[ma50.data.length - 1]}
          previousValue={ma50.data[ma50.data.length - 2]}
        />
      </View>

      <View style={styles.section}>
        <Text style={styles.sectionTitle}>Momentum</Text>
        <View style={styles.row}>
          <Text>RSI: {rsi.currentLevel.value?.toFixed(2)}</Text>
          <Text
            style={[
              styles.badge,
              rsi.currentLevel.level === "overbought" && styles.red,
              rsi.currentLevel.level === "oversold" && styles.green,
            ]}
          >
            {rsi.currentLevel.level}
          </Text>
        </View>
        <View style={styles.row}>
          <Text>MACD Signal:</Text>
          <Text
            style={[
              styles.badge,
              macd.currentSignal === "buy" && styles.green,
              macd.currentSignal === "sell" && styles.red,
            ]}
          >
            {macd.currentSignal}
          </Text>
        </View>
      </View>

      <View style={styles.section}>
        <Text style={styles.sectionTitle}>Bollinger Bands</Text>
        <Text>Upper: {boll.upper[boll.upper.length - 1]?.toFixed(2)}</Text>
        <Text>Middle: {boll.middle[boll.middle.length - 1]?.toFixed(2)}</Text>
        <Text>Lower: {boll.lower[boll.lower.length - 1]?.toFixed(2)}</Text>
        <Text style={styles.badge}>Position: {boll.currentBands.position}</Text>
      </View>
    </ScrollView>
  );
}

const styles = StyleSheet.create({
  container: { flex: 1, padding: 20 },
  title: { fontSize: 28, fontWeight: "bold", marginBottom: 20 },
  overallSignal: {
    padding: 20,
    borderRadius: 10,
    marginBottom: 20,
  },
  bullish: { backgroundColor: "#d4edda" },
  bearish: { backgroundColor: "#f8d7da" },
  neutral: { backgroundColor: "#fff3cd" },
  overallText: { fontSize: 18, fontWeight: "bold", textAlign: "center" },
  section: {
    marginVertical: 15,
    padding: 15,
    backgroundColor: "#f8f9fa",
    borderRadius: 8,
  },
  sectionTitle: {
    fontSize: 18,
    fontWeight: "bold",
    marginBottom: 10,
  },
  row: {
    flexDirection: "row",
    justifyContent: "space-between",
    alignItems: "center",
    marginVertical: 5,
  },
  badge: {
    paddingHorizontal: 10,
    paddingVertical: 3,
    borderRadius: 5,
    fontWeight: "bold",
    backgroundColor: "#e9ecef",
  },
  red: { backgroundColor: "#f8d7da", color: "#721c24" },
  green: { backgroundColor: "#d4edda", color: "#155724" },
});
```

---

## Example 5: Real-time Updates

Handle real-time price updates efficiently.

```typescript
import React, { useState, useEffect, useMemo } from "react";
import { View, Text } from "react-native";
import { useQuickMA, useQuickRSI } from "chart-library-native/src";

export default function RealtimeChart() {
  const [prices, setPrices] = useState<number[]>([100]);

  // Simulate real-time price updates
  useEffect(() => {
    const interval = setInterval(() => {
      setPrices((prev) => {
        const lastPrice = prev[prev.length - 1];
        const change = (Math.random() - 0.5) * 2;
        const newPrice = lastPrice + change;

        // Keep last 1000 candles only (performance optimization)
        const newPrices = [...prev, newPrice];
        return newPrices.slice(-1000);
      });
    }, 1000);

    return () => clearInterval(interval);
  }, []);

  // Memoize to prevent recalculation on every render
  const recentPrices = useMemo(() => prices.slice(-200), [prices]);

  const ma = useQuickMA(recentPrices);
  const rsi = useQuickRSI(recentPrices);

  return (
    <View style={{ padding: 20 }}>
      <Text>Price: ${prices[prices.length - 1].toFixed(2)}</Text>
      <Text>MA20: ${ma.lastValues.current?.toFixed(2)}</Text>
      <Text>RSI14: {rsi.currentLevel.value?.toFixed(2)}</Text>
      <Text>Updates: {prices.length}</Text>
    </View>
  );
}
```

---

## Example 6: KDJ with Candle Data

Using KDJ indicator with full candle data.

```typescript
import { useQuickKDJ } from "chart-library-native/src";

const candleData = [
  { high: 105, low: 98, close: 102 },
  { high: 106, low: 100, close: 104 },
  { high: 108, low: 103, close: 106 },
  // ... more candles
];

export default function KDJIndicator() {
  const kdj = useQuickKDJ(candleData);

  return (
    <View>
      <Text>K: {kdj.k[kdj.k.length - 1]?.toFixed(2)}</Text>
      <Text>D: {kdj.d[kdj.d.length - 1]?.toFixed(2)}</Text>
      <Text>J: {kdj.j[kdj.j.length - 1]?.toFixed(2)}</Text>
      <Text>Signal: {kdj.currentSignal}</Text>
    </View>
  );
}
```

---

## Tips & Best Practices

### 1. Memoization

Always memoize your price data to prevent unnecessary recalculations:

```typescript
const closes = useMemo(() => marketData.map((d) => d.close), [marketData]);
```

### 2. Data Windowing

For real-time apps, keep only recent data:

```typescript
// Keep last 1000 candles
const recentData = prices.slice(-1000);
```

### 3. Error Handling

Always check for errors:

```typescript
if (ma.error) {
  return <Text>Error: {ma.error.message}</Text>;
}
```

### 4. Loading States

Show loading indicators:

```typescript
if (ma.loading) {
  return <ActivityIndicator />;
}
```

---

## See Also

- [Getting Started](./GETTING_STARTED.md)
- [API Reference](./API_REFERENCE.md)
- [Troubleshooting](./TROUBLESHOOTING.md)

---

Made with ❤️ for React Native traders
