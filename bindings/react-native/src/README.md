# 📚 High-Level API Wrapper - Usage Guide

## 🎯 Two-Tier API Architecture

### **Tier 1: Simplified API** ⭐ (90% use cases)
- Zero configuration
- Pre-configured defaults
- Built-in signal calculations
- Ready-to-use components

### **Tier 2: Advanced API** (10% use cases)
- Full customization
- Custom parameters
- Direct control

---

## 🚀 Quick Start (Tier 1)

### Example 1: Simple MA

```typescript
import { useQuickMA, QuickIndicatorDisplay } from 'chart-library-native/src';

const MyComponent = () => {
  const closes = [100, 101, 102, 101, 100, 99, 98, 99, 100, 101];
  const { data, lastValues, loading } = useQuickMA(closes);

  return (
    <View>
      <QuickIndicatorDisplay 
        name="MA20"
        value={lastValues.current}
        previousValue={lastValues.previous}
      />
      <Text>Trend: {lastValues.trend}</Text>
    </View>
  );
};
```

### Example 2: Multiple Indicators

```typescript
import { 
  useQuickMA, 
  useQuickRSI, 
  useQuickMACD,
  QuickIndicatorDisplay 
} from 'chart-library-native/src';

const Dashboard = () => {
  const closes = [100, 101, 102, 101, 100, 99, 98, 99, 100, 101];
  
  const ma = useQuickMA(closes);
  const rsi = useQuickRSI(closes);
  const macd = useQuickMACD(closes);

  return (
    <ScrollView>
      <QuickIndicatorDisplay 
        name="MA20"
        value={ma.lastValues.current}
      />
      
      <QuickIndicatorDisplay 
        name="RSI14"
        value={rsi.currentLevel.value}
        color={rsi.currentLevel.level === 'overbought' ? '#f44336' : '#4CAF50'}
      />
      
      <View>
        <Text>MACD Signal: {macd.currentSignal.signal}</Text>
      </View>
    </ScrollView>
  );
};
```

---

## 🔧 Advanced Usage (Tier 2)

### Custom MA Period

```typescript
import { useMA } from 'chart-library-native/src';

const CustomMA = () => {
  const closes = [100, 101, 102, 101, 100, 99, 98, 99, 100, 101];
  
  // Custom period: MA50
  const { data, loading } = useMA(closes, {
    period: 50,
    type: 'simple'
  });

  return <Text>MA50: {data[data.length - 1]}</Text>;
};
```

### Custom MACD Settings

```typescript
import { useMACD } from 'chart-library-native/src';

const CustomMACD = () => {
  const closes = [100, 101, 102, 101, 100, 99, 98, 99, 100, 101];
  
  // Custom MACD: fast=8, slow=21, signal=5
  const { macd, signal, histogram } = useMACD(closes, {
    fast: 8,
    slow: 21,
    signal: 5
  });

  return (
    <View>
      <Text>MACD: {macd[macd.length - 1]}</Text>
      <Text>Signal: {signal[signal.length - 1]}</Text>
    </View>
  );
};
```

---

## 📊 Available Tier 1 Hooks

| Hook | Default | Description |
|------|---------|-------------|
| `useQuickMA` | MA20 | Simple Moving Average |
| `useQuickEMA` | EMA12 | Exponential Moving Average |
| `useQuickMACD` | 12/26/9 | MACD with signal calculation |
| `useQuickRSI` | RSI14 | RSI with overbought/oversold levels |
| `useQuickKDJ` | 9/3/3 | KDJ Stochastic |
| `useQuickBollinger` | BB(20,2) | Bollinger Bands |
| `useQuickDMI` | DMI(14) | Directional Movement Index |

---

## 🎨 Components

### QuickIndicatorDisplay

Pre-built component to display indicator values:

```typescript
<QuickIndicatorDisplay 
  name="MA20"
  value={106.5}
  previousValue={105.8}
  decimals={2}
  color="#1f77b4"
  status="success"
/>
```

**Props:**
- `name`: Indicator name
- `value`: Current value
- `previousValue`: Previous value (optional, for trend calculation)
- `decimals`: Number of decimal places (default: 2)
- `color`: Text color (default: '#1f77b4')
- `status`: 'success' | 'error'
- `error`: Error message (if status is 'error')

---

## 📝 Migration: Tier 1 → Tier 2

```typescript
// Start with Tier 1
import { useQuickMA } from 'chart-library-native/src';
const { data } = useQuickMA(closes);

// Later, migrate to Tier 2 for custom period
import { useMA } from 'chart-library-native/src';
const { data } = useMA(closes, { period: 50, type: 'simple' });

// Zero breaking changes!
```

---

## 🔗 Architecture

```
┌─────────────────────────────────┐
│   Tier 1: Simplified API        │
│   useQuickMA, useQuickRSI, etc. │
└──────────────┬──────────────────┘
               │
┌──────────────▼──────────────────┐
│   Tier 2: Advanced API          │
│   useMA, useRSI, useMACD, etc.  │
└──────────────┬──────────────────┘
               │
┌──────────────▼──────────────────┐
│   Low-Level: ChartLibrary       │
│   Direct JSI calls              │
└──────────────┬──────────────────┘
               │
┌──────────────▼──────────────────┐
│   C API Layer                   │
│   chart_calculate_ma, etc.     │
└──────────────┬──────────────────┘
               │
┌──────────────▼──────────────────┐
│   C++ Core                      │
│   calculateMA, calculateRSI, etc│
└─────────────────────────────────┘
```

---

## ✅ Benefits

### Tier 1 Benefits:
- ✅ Zero configuration
- ✅ Industry-standard defaults
- ✅ Built-in signal calculations
- ✅ Ready-to-use components
- ✅ Perfect for 90% of use cases

### Tier 2 Benefits:
- ✅ Full customization
- ✅ Any parameters
- ✅ Advanced features
- ✅ Direct control

---

## 📚 More Examples

See `examples/` directory for complete examples:
- Simple dashboard
- Multiple indicators
- Custom configurations
- Chart integration

