# ⚡ Quick Reference - chart-library-native

One-page cheat sheet for chart-library-native.

---

## Installation

```bash
npm install chart-library-native
```

---

## Import

```typescript
// Tier 1 (Pre-configured)
import {
  useQuickMA,
  useQuickEMA,
  useQuickMACD,
  useQuickRSI,
  useQuickKDJ,
  useQuickBollinger,
  useQuickDMI,
  QuickIndicatorDisplay,
} from "chart-library-native/src";

// Tier 2 (Advanced)
import {
  useMA,
  useEMA,
  useMACD,
  useRSI,
  useKDJ,
  useBollinger,
  useDMI,
  useMultipleIndicators,
} from "chart-library-native/src";

// Types
import type {
  CandleData,
  MACDResult,
  KDJResult,
} from "chart-library-native/src";
```

---

## Tier 1 API (Quick & Easy)

```typescript
// Moving Average (MA20)
const ma = useQuickMA(closes);
ma.lastValues.current; // Latest MA value
ma.trend; // 'up' | 'down' | 'neutral'

// RSI (RSI14)
const rsi = useQuickRSI(closes);
rsi.currentLevel.value; // RSI value
rsi.currentLevel.level; // 'overbought' | 'oversold' | 'neutral'

// MACD (12/26/9)
const macd = useQuickMACD(closes);
macd.currentSignal; // 'buy' | 'sell' | 'neutral'
macd.histogram; // Array of histogram values

// Bollinger Bands (20/2)
const boll = useQuickBollinger(closes);
boll.currentBands.position; // 'above' | 'within' | 'below'

// KDJ (9/3/3)
const kdj = useQuickKDJ(candleData);
kdj.currentSignal; // 'overbought' | 'oversold' | 'neutral'

// DMI (14)
const dmi = useQuickDMI(candleData);
dmi.currentTrend.direction; // 'bullish' | 'bearish' | 'neutral'
dmi.currentTrend.strength; // 'strong' | 'weak'
```

---

## Tier 2 API (Customizable)

```typescript
// Custom MA
const ma50 = useMA(closes, { period: 50, type: "simple" });
const ema200 = useMA(closes, { period: 200, type: "exponential" });

// Custom RSI
const rsi21 = useRSI(closes, { period: 21 });

// Custom MACD
const macd = useMACD(closes, { fast: 10, slow: 20, signal: 5 });

// Custom Bollinger
const boll = useBollinger(closes, { period: 30, k: 2.5 });

// Multiple indicators at once
const indicators = useMultipleIndicators(closes, {
  ma: { period: 20, type: "simple" },
  rsi: { period: 14 },
  macd: { fast: 12, slow: 26, signal: 9 },
});
```

---

## Data Structures

```typescript
// For MA, EMA, RSI, MACD, Bollinger
const closes: number[] = [100, 101, 102, 103, ...];

// For KDJ
const candleData: CandleData[] = [
  { high: 105, low: 98, close: 102 },
  { high: 106, low: 100, close: 104 },
];

// For DMI
const fullCandleData: CandleData[] = [
  { open: 100, high: 105, low: 98, close: 102 },
  { open: 102, high: 106, low: 100, close: 104 },
];
```

---

## Common Patterns

### Memoize Data

```typescript
const closes = useMemo(() => data.map((d) => d.close), [data]);
```

### Handle Errors

```typescript
if (ma.error) return <Text>Error: {ma.error.message}</Text>;
```

### Check Loading

```typescript
if (ma.loading) return <ActivityIndicator />;
```

### Validate Data

```typescript
const value = ma.lastValues.current;
if (value === null || isNaN(value)) {
  return <Text>Insufficient data</Text>;
}
```

### Limit Data Size

```typescript
const recentData = closes.slice(-1000);
```

---

## Component

```typescript
<QuickIndicatorDisplay
  name="MA20"
  value={ma.lastValues.current}
  previousValue={ma.lastValues.previous}
  decimals={2}
/>
```

---

## All 20 Indicators

| Indicator   | Default | Tier 1 | Tier 2 |
| ----------- | ------- | ------ | ------ |
| MA          | 20      | ✅     | ✅     |
| EMA         | 12      | ✅     | ✅     |
| WMA         | -       | ❌     | ✅     |
| MACD        | 12/26/9 | ✅     | ✅     |
| RSI         | 14      | ✅     | ✅     |
| KDJ         | 9/3/3   | ✅     | ✅     |
| Bollinger   | 20/2    | ✅     | ✅     |
| DMI         | 14      | ✅     | ✅     |
| ADX         | 14      | ❌     | ✅     |
| OBV         | -       | ❌     | ✅     |
| CCI         | 20      | ❌     | ✅     |
| ATR         | 14      | ❌     | ✅     |
| Williams %R | 14      | ❌     | ✅     |
| ROC         | 14      | ❌     | ✅     |
| MFI         | 14      | ❌     | ✅     |
| SAR         | -       | ❌     | ✅     |
| Ichimoku    | 9/26/52 | ❌     | ✅     |
| Stochastic  | 14      | ❌     | ✅     |
| Momentum    | 14      | ❌     | ✅     |
| Volume MA   | 20      | ❌     | ✅     |

---

## Performance

- All calculations in C++ core
- Sub-millisecond performance
- Zero serialization overhead (JSI)

**Benchmarks (1000 candles)**:

- MA20: ~0.5ms
- RSI14: ~2.1ms
- MACD: ~1.2ms

---

## Links

- 📖 [Full Documentation](./GETTING_STARTED.md)
- 📚 [API Reference](./API_REFERENCE.md)
- 💡 [Examples](./EXAMPLES.md)
- 🔧 [Troubleshooting](./TROUBLESHOOTING.md)
- 📦 [NPM](https://www.npmjs.com/package/chart-library-native)

---

Made with ❤️ for React Native traders
