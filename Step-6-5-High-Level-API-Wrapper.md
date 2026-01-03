# 📚 BƯỚC 6.5: High-Level API Wrapper (Easy-to-Use)

---

## 🎯 Mục Tiêu

Tạo **2 layer API** để developers dễ sử dụng:

### **Tier 1: Simplified API** ⭐ (90% use cases)
- Import một hàm → sử dụng ngay
- Pre-configured default values
- Built-in UI components
- Zero configuration

### **Tier 2: Advanced API** (10% use cases)
- Customizable parameters
- Custom hooks
- Advanced options
- Direct control

---

## 1. Tier 1: Pre-Built High-Level API

### **File: src/index.ts (Main Export)**

```typescript
// ============================================================================
// 📄 src/index.ts
// Main export - Simplified API cho 90% use cases
// ============================================================================

// ========== TIER 1: SIMPLIFIED API (No configuration needed) ==========

export { useQuickMA } from './api/tier1/useQuickMA';
export { useQuickEMA } from './api/tier1/useQuickEMA';
export { useQuickMACD } from './api/tier1/useQuickMACD';
export { useQuickRSI } from './api/tier1/useQuickRSI';
export { useQuickKDJ } from './api/tier1/useQuickKDJ';
export { useQuickBollinger } from './api/tier1/useQuickBollinger';
export { useQuickDMI } from './api/tier1/useQuickDMI';

export { 
  ChartCard,
  SimpleLineChart,
  MAChart,
  MACDChart,
  RSIChart,
  KDJChart,
  BollingerChart,
  QuickIndicatorDisplay
} from './api/tier1/components';

// ========== TIER 2: ADVANCED API (Full customization) ==========

export {
  useMA,
  useEMA,
  useWMA,
  useMACD,
  useRSI,
  useKDJ,
  useBollinger,
  useDMI,
  useMultipleIndicators
} from './hooks/useIndicators';

export { ChartService } from './services/ChartService';

// ========== TYPES ==========

export type { CandleData, MAResult, MACDResult, KDJResult, BOLLResult, DMIResult } 
  from './types';
```

---

## 2. Tier 1: Simplified Hooks (Pre-Configured)

### **File: src/api/tier1/useQuickMA.ts**

```typescript
// ============================================================================
// 📄 src/api/tier1/useQuickMA.ts
// Tier 1 API: Simple Moving Average
// Usage: const { data, loading, error } = useQuickMA(closes);
// ============================================================================

import { useMA } from '../../hooks/useIndicators';

interface UseQuickMAResult {
  data: number[];
  loading: boolean;
  error?: string;
  // Values from last 5 candles
  lastValues: {
    current: number | null;
    previous: number | null;
    trend: 'up' | 'down' | 'flat';
  };
  status: 'success' | 'error';
}

/**
 * Quick Moving Average Hook - No configuration needed
 * 
 * Default: MA20 (most common period for day traders)
 * 
 * @param closes - Array of close prices
 * @returns { data, loading, error, lastValues, status }
 * 
 * @example
 * const { data, lastValues } = useQuickMA(closePrices);
 * console.log(`MA20: ${lastValues.current}, Trend: ${lastValues.trend}`);
 */
export const useQuickMA = (closes: number[]) => {
  const { data, loading, status, error } = useMA(closes, {
    period: 20,
    type: 'simple'
  });

  // Calculate trend
  const validData = data.filter(v => Number.isFinite(v));
  const lastValues = {
    current: validData.length > 0 ? validData[validData.length - 1] : null,
    previous: validData.length > 1 ? validData[validData.length - 2] : null,
    trend: (() => {
      if (validData.length < 2) return 'flat' as const;
      const curr = validData[validData.length - 1];
      const prev = validData[validData.length - 2];
      return curr > prev ? 'up' : curr < prev ? 'down' : 'flat';
    })()
  };

  return {
    data,
    loading,
    error,
    lastValues,
    status
  } as UseQuickMAResult;
};
```

### **File: src/api/tier1/useQuickEMA.ts**

```typescript
// ============================================================================
// 📄 src/api/tier1/useQuickEMA.ts
// Tier 1 API: Exponential Moving Average
// ============================================================================

import { useEMA } from '../../hooks/useIndicators';

interface UseQuickEMAResult {
  data: number[];
  loading: boolean;
  error?: string;
  lastValues: {
    current: number | null;
    previous: number | null;
    trend: 'up' | 'down' | 'flat';
  };
  status: 'success' | 'error';
}

/**
 * Quick EMA Hook - No configuration needed
 * 
 * Default: EMA12 (fast EMA, commonly used with EMA26)
 * 
 * @param closes - Array of close prices
 * @returns { data, loading, error, lastValues, status }
 */
export const useQuickEMA = (closes: number[]) => {
  const { data, loading, status, error } = useEMA(closes, {
    period: 12,
    type: 'exponential'
  });

  const validData = data.filter(v => Number.isFinite(v));
  const lastValues = {
    current: validData.length > 0 ? validData[validData.length - 1] : null,
    previous: validData.length > 1 ? validData[validData.length - 2] : null,
    trend: (() => {
      if (validData.length < 2) return 'flat' as const;
      const curr = validData[validData.length - 1];
      const prev = validData[validData.length - 2];
      return curr > prev ? 'up' : curr < prev ? 'down' : 'flat';
    })()
  };

  return { data, loading, error, lastValues, status };
};
```

### **File: src/api/tier1/useQuickMACD.ts**

```typescript
// ============================================================================
// 📄 src/api/tier1/useQuickMACD.ts
// Tier 1 API: MACD (Standard settings)
// ============================================================================

import { useMACD } from '../../hooks/useIndicators';

interface UseQuickMACDResult {
  macd: number[];
  signal: number[];
  histogram: number[];
  loading: boolean;
  error?: string;
  currentSignal: {
    macdValue: number | null;
    signalValue: number | null;
    histogramValue: number | null;
    // Buy signal: MACD > Signal AND Histogram > 0
    // Sell signal: MACD < Signal AND Histogram < 0
    signal: 'buy' | 'sell' | 'neutral';
  };
  status: 'success' | 'error';
}

/**
 * Quick MACD Hook - Industry standard settings
 * 
 * Default: fast=12, slow=26, signal=9 (most common)
 * 
 * @param closes - Array of close prices
 * @returns { macd, signal, histogram, currentSignal, loading, error, status }
 */
export const useQuickMACD = (closes: number[]) => {
  const { macd, signal, histogram, loading, status, error } = useMACD(closes, {
    fast: 12,
    slow: 26,
    signal: 9
  });

  // Calculate trade signal
  const validMacd = macd.filter(v => Number.isFinite(v));
  const validSignal = signal.filter(v => Number.isFinite(v));
  const validHist = histogram.filter(v => Number.isFinite(v));

  const currentSignal = {
    macdValue: validMacd.length > 0 ? validMacd[validMacd.length - 1] : null,
    signalValue: validSignal.length > 0 ? validSignal[validSignal.length - 1] : null,
    histogramValue: validHist.length > 0 ? validHist[validHist.length - 1] : null,
    signal: (() => {
      if (validMacd.length === 0 || validSignal.length === 0 || validHist.length === 0) {
        return 'neutral' as const;
      }
      const h = validHist[validHist.length - 1];
      const m = validMacd[validMacd.length - 1];
      const s = validSignal[validSignal.length - 1];
      return m > s && h > 0 ? 'buy' : m < s && h < 0 ? 'sell' : 'neutral';
    })()
  };

  return { macd, signal, histogram, loading, error, currentSignal, status };
};
```

### **File: src/api/tier1/useQuickRSI.ts**

```typescript
// ============================================================================
// 📄 src/api/tier1/useQuickRSI.ts
// Tier 1 API: RSI (Relative Strength Index)
// ============================================================================

import { useRSI } from '../../hooks/useIndicators';

interface UseQuickRSIResult {
  data: number[];
  loading: boolean;
  error?: string;
  currentLevel: {
    value: number | null;
    level: 'overbought' | 'oversold' | 'neutral';
    // RSI > 70: Overbought (sell signal)
    // RSI < 30: Oversold (buy signal)
    // 30-70: Neutral
  };
  status: 'success' | 'error';
}

/**
 * Quick RSI Hook - Standard RSI14
 * 
 * @param closes - Array of close prices
 * @returns { data, loading, error, currentLevel, status }
 */
export const useQuickRSI = (closes: number[]) => {
  const { data, loading, status, error } = useRSI(closes, { period: 14 });

  const validData = data.filter(v => Number.isFinite(v));
  const value = validData.length > 0 ? validData[validData.length - 1] : null;

  const currentLevel = {
    value,
    level: value === null ? 'neutral' : value > 70 ? 'overbought' : value < 30 ? 'oversold' : 'neutral'
  };

  return { data, loading, error, currentLevel, status };
};
```

### **File: src/api/tier1/useQuickKDJ.ts**

```typescript
// ============================================================================
// 📄 src/api/tier1/useQuickKDJ.ts
// Tier 1 API: KDJ Stochastic
// ============================================================================

import { useKDJ } from '../../hooks/useIndicators';
import type { CandleData } from '../../types';

interface UseQuickKDJResult {
  k: number[];
  d: number[];
  j: number[];
  loading: boolean;
  error?: string;
  currentValues: {
    k: number | null;
    d: number | null;
    j: number | null;
    signal: 'buy' | 'sell' | 'neutral';
  };
  status: 'success' | 'error';
}

/**
 * Quick KDJ Hook - Standard KDJ(9,3,3)
 * 
 * @param candleData - Array of candle data with OHLC
 * @returns { k, d, j, currentValues, loading, error, status }
 */
export const useQuickKDJ = (candleData: CandleData[]) => {
  const { k, d, j, loading, status, error } = useKDJ(candleData, {
    n: 9,
    m1: 3,
    m2: 3
  });

  const validK = k.filter(v => Number.isFinite(v));
  const validD = d.filter(v => Number.isFinite(v));
  const validJ = j.filter(v => Number.isFinite(v));

  const currentValues = {
    k: validK.length > 0 ? validK[validK.length - 1] : null,
    d: validD.length > 0 ? validD[validD.length - 1] : null,
    j: validJ.length > 0 ? validJ[validJ.length - 1] : null,
    signal: (() => {
      if (validK.length === 0 || validD.length === 0) return 'neutral' as const;
      const k = validK[validK.length - 1];
      const d = validD[validD.length - 1];
      return k > d && k < 80 ? 'buy' : k < d && k > 20 ? 'sell' : 'neutral';
    })()
  };

  return { k, d, j, loading, error, currentValues, status };
};
```

### **File: src/api/tier1/useQuickBollinger.ts**

```typescript
// ============================================================================
// 📄 src/api/tier1/useQuickBollinger.ts
// Tier 1 API: Bollinger Bands
// ============================================================================

import { useBollinger } from '../../hooks/useIndicators';

interface UseQuickBollingerResult {
  upper: number[];
  middle: number[];
  lower: number[];
  loading: boolean;
  error?: string;
  currentBands: {
    upper: number | null;
    middle: number | null;
    lower: number | null;
    price: number | null;
    position: 'above' | 'within' | 'below';
  };
  status: 'success' | 'error';
}

/**
 * Quick Bollinger Bands Hook - Standard BB(20,2)
 * 
 * @param closes - Array of close prices
 * @returns { upper, middle, lower, currentBands, loading, error, status }
 */
export const useQuickBollinger = (closes: number[]) => {
  const { upper, middle, lower, loading, status, error } = useBollinger(closes, {
    period: 20,
    k: 2.0
  });

  const validUpper = upper.filter(v => Number.isFinite(v));
  const validMiddle = middle.filter(v => Number.isFinite(v));
  const validLower = lower.filter(v => Number.isFinite(v));

  const u = validUpper.length > 0 ? validUpper[validUpper.length - 1] : null;
  const m = validMiddle.length > 0 ? validMiddle[validMiddle.length - 1] : null;
  const l = validLower.length > 0 ? validLower[validLower.length - 1] : null;
  const price = closes.length > 0 ? closes[closes.length - 1] : null;

  const currentBands = {
    upper: u,
    middle: m,
    lower: l,
    price,
    position: ((): 'above' | 'within' | 'below' => {
      if (u === null || l === null || price === null) return 'within';
      return price > u ? 'above' : price < l ? 'below' : 'within';
    })()
  };

  return { upper, middle, lower, loading, error, currentBands, status };
};
```

### **File: src/api/tier1/useQuickDMI.ts**

```typescript
// ============================================================================
// 📄 src/api/tier1/useQuickDMI.ts
// Tier 1 API: DMI (Directional Movement Index)
// ============================================================================

import { useDMI } from '../../hooks/useIndicators';
import type { CandleData } from '../../types';

interface UseQuickDMIResult {
  pdi: number[];
  mdi: number[];
  adx: number[];
  adxr: number[];
  loading: boolean;
  error?: string;
  currentTrend: {
    pdi: number | null;
    mdi: number | null;
    adx: number | null;
    direction: 'uptrend' | 'downtrend' | 'no_trend';
    strength: 'strong' | 'moderate' | 'weak';
  };
  status: 'success' | 'error';
}

/**
 * Quick DMI Hook - Standard DMI(14)
 * 
 * ADX > 25: Strong trend
 * ADX 20-25: Moderate trend
 * ADX < 20: Weak trend / No trend
 * 
 * @param candleData - Array of candle data
 * @returns { pdi, mdi, adx, adxr, currentTrend, loading, error, status }
 */
export const useQuickDMI = (candleData: CandleData[]) => {
  const { pdi, mdi, adx, adxr, loading, status, error } = useDMI(candleData, {
    period: 14
  });

  const validPDI = pdi.filter(v => Number.isFinite(v));
  const validMDI = mdi.filter(v => Number.isFinite(v));
  const validADX = adx.filter(v => Number.isFinite(v));

  const pdiVal = validPDI.length > 0 ? validPDI[validPDI.length - 1] : null;
  const mdiVal = validMDI.length > 0 ? validMDI[validMDI.length - 1] : null;
  const adxVal = validADX.length > 0 ? validADX[validADX.length - 1] : null;

  const currentTrend = {
    pdi: pdiVal,
    mdi: mdiVal,
    adx: adxVal,
    direction: ((): 'uptrend' | 'downtrend' | 'no_trend' => {
      if (pdiVal === null || mdiVal === null) return 'no_trend';
      return pdiVal > mdiVal ? 'uptrend' : mdiVal > pdiVal ? 'downtrend' : 'no_trend';
    })(),
    strength: ((): 'strong' | 'moderate' | 'weak' => {
      if (adxVal === null) return 'weak';
      return adxVal > 25 ? 'strong' : adxVal > 20 ? 'moderate' : 'weak';
    })()
  };

  return { pdi, mdi, adx, adxr, loading, error, currentTrend, status };
};
```

---

## 3. Tier 1: Pre-Built UI Components

### **File: src/api/tier1/components/index.ts**

```typescript
// ============================================================================
// 📄 src/api/tier1/components/index.ts
// Pre-built components ready to use
// ============================================================================

export { ChartCard } from './ChartCard';
export { SimpleLineChart } from './SimpleLineChart';
export { MAChart } from './MAChart';
export { MACDChart } from './MACDChart';
export { RSIChart } from './RSIChart';
export { KDJChart } from './KDJChart';
export { BollingerChart } from './BollingerChart';
export { QuickIndicatorDisplay } from './QuickIndicatorDisplay';
```

### **File: src/api/tier1/components/QuickIndicatorDisplay.tsx**

```typescript
// ============================================================================
// 📄 src/api/tier1/components/QuickIndicatorDisplay.tsx
// Pre-built component to display any indicator
// ============================================================================

import React from 'react';
import { View, Text, StyleSheet } from 'react-native';

interface QuickIndicatorDisplayProps {
  name: string;
  value: number | null;
  previousValue?: number | null;
  decimals?: number;
  color?: string;
  status?: 'success' | 'error';
  error?: string;
}

/**
 * Pre-built indicator display component
 * 
 * @example
 * <QuickIndicatorDisplay 
 *   name="MA20" 
 *   value={106.5}
 *   previousValue={105.8}
 *   status="success"
 * />
 */
export const QuickIndicatorDisplay: React.FC<QuickIndicatorDisplayProps> = ({
  name,
  value,
  previousValue,
  decimals = 2,
  color = '#1f77b4',
  status = 'success',
  error
}) => {
  const formattedValue = value !== null ? value.toFixed(decimals) : 'N/A';
  const change = 
    value !== null && previousValue !== null
      ? ((value - previousValue) / Math.abs(previousValue) * 100).toFixed(2)
      : null;

  const changeColor = change && parseFloat(change) > 0 ? '#4CAF50' : '#f44336';

  return (
    <View style={styles.container}>
      <View style={styles.header}>
        <Text style={styles.name}>{name}</Text>
        {status === 'error' && (
          <Text style={styles.error}>❌ {error || 'Error'}</Text>
        )}
      </View>
      
      <View style={styles.content}>
        <Text style={[styles.value, { color }]}>
          {formattedValue}
        </Text>
        
        {change !== null && (
          <Text style={[styles.change, { color: changeColor }]}>
            {parseFloat(change) > 0 ? '↑' : '↓'} {change}%
          </Text>
        )}
      </View>
    </View>
  );
};

const styles = StyleSheet.create({
  container: {
    padding: 12,
    backgroundColor: '#fff',
    borderRadius: 8,
    marginVertical: 6,
    borderLeftWidth: 4,
    borderLeftColor: '#1f77b4'
  },
  header: {
    flexDirection: 'row',
    justifyContent: 'space-between',
    alignItems: 'center'
  },
  name: {
    fontSize: 12,
    fontWeight: '600',
    color: '#666'
  },
  error: {
    fontSize: 10,
    color: '#f44336'
  },
  content: {
    flexDirection: 'row',
    justifyContent: 'space-between',
    alignItems: 'baseline',
    marginTop: 8
  },
  value: {
    fontSize: 18,
    fontWeight: 'bold'
  },
  change: {
    fontSize: 12,
    fontWeight: '600'
  }
});
```

### **File: src/api/tier1/components/SimpleLineChart.tsx**

```typescript
// ============================================================================
// 📄 src/api/tier1/components/SimpleLineChart.tsx
// Pre-built simple line chart
// ============================================================================

import React from 'react';
import { View, Dimensions } from 'react-native';
import { LineChart } from 'react-native-chart-kit';

interface SimpleLineChartProps {
  data: number[];
  title?: string;
  color?: string;
  height?: number;
}

/**
 * Pre-built simple line chart component
 * Automatically handles data formatting and styling
 */
export const SimpleLineChart: React.FC<SimpleLineChartProps> = ({
  data,
  title = 'Chart',
  color = '#1f77b4',
  height = 250
}) => {
  const screenWidth = Dimensions.get('window').width;
  
  // Filter out NaN values and get last 20 points
  const validData = data
    .filter(v => Number.isFinite(v))
    .slice(-20);

  if (validData.length === 0) {
    return <View />;
  }

  return (
    <LineChart
      data={{
        labels: validData.map((_, i) => `${i + 1}`),
        datasets: [
          {
            data: validData,
            color: () => color,
            strokeWidth: 2
          }
        ]
      }}
      width={screenWidth - 32}
      height={height}
      chartConfig={{
        backgroundColor: '#ffffff',
        backgroundGradientFrom: '#ffffff',
        backgroundGradientTo: '#f0f0f0',
        color: (opacity = 1) => `rgba(0, 0, 0, ${opacity})`,
        labelColor: (opacity = 1) => `rgba(0, 0, 0, ${opacity})`
      }}
      bezier
      style={{
        borderRadius: 8,
        marginVertical: 8
      }}
    />
  );
};
```

### **File: src/api/tier1/components/MAChart.tsx**

```typescript
// ============================================================================
// 📄 src/api/tier1/components/MAChart.tsx
// Pre-built MA chart with price
// ============================================================================

import React from 'react';
import { View, Text, StyleSheet } from 'react-native';
import { LineChart } from 'react-native-chart-kit';
import { Dimensions } from 'react-native';

interface MAChartProps {
  closes: number[];
  maValues: number[];
  title?: string;
}

/**
 * Pre-built MA chart showing price + MA line together
 */
export const MAChart: React.FC<MAChartProps> = ({
  closes,
  maValues,
  title = 'Price vs MA20'
}) => {
  const screenWidth = Dimensions.get('window').width;
  
  // Filter and get last 20
  const lastN = 20;
  const closesData = closes.slice(-lastN);
  const maData = maValues.slice(-lastN);

  const validClosesData = closesData.filter(v => Number.isFinite(v));
  const validMaData = maData.filter(v => Number.isFinite(v));

  if (validClosesData.length === 0) {
    return <View />;
  }

  return (
    <View style={styles.container}>
      <Text style={styles.title}>{title}</Text>
      <LineChart
        data={{
          labels: validClosesData.map((_, i) => `${i + 1}`),
          datasets: [
            {
              data: validClosesData,
              color: () => '#1f77b4',
              strokeWidth: 1.5
            },
            {
              data: validMaData,
              color: () => '#ff7f0e',
              strokeWidth: 2.5
            }
          ]
        }}
        width={screenWidth - 32}
        height={250}
        chartConfig={{
          backgroundColor: '#ffffff',
          backgroundGradientFrom: '#ffffff',
          backgroundGradientTo: '#f0f0f0',
          color: (opacity = 1) => `rgba(0, 0, 0, ${opacity})`
        }}
        bezier
        style={styles.chart}
      />
      <View style={styles.legend}>
        <View style={styles.legendItem}>
          <View style={[styles.legendColor, { backgroundColor: '#1f77b4' }]} />
          <Text style={styles.legendText}>Price</Text>
        </View>
        <View style={styles.legendItem}>
          <View style={[styles.legendColor, { backgroundColor: '#ff7f0e' }]} />
          <Text style={styles.legendText}>MA20</Text>
        </View>
      </View>
    </View>
  );
};

const styles = StyleSheet.create({
  container: {
    backgroundColor: '#fff',
    borderRadius: 8,
    padding: 12,
    marginVertical: 8
  },
  title: {
    fontSize: 14,
    fontWeight: '600',
    marginBottom: 8,
    color: '#333'
  },
  chart: {
    borderRadius: 8
  },
  legend: {
    flexDirection: 'row',
    justifyContent: 'center',
    marginTop: 12,
    gap: 20
  },
  legendItem: {
    flexDirection: 'row',
    alignItems: 'center',
    gap: 6
  },
  legendColor: {
    width: 12,
    height: 12,
    borderRadius: 2
  },
  legendText: {
    fontSize: 12,
    color: '#666'
  }
});
```

---

## 4. Usage Example: Tier 1 (Simple)

### **File: examples/SimplestExample.tsx**

```typescript
// ============================================================================
// 📄 examples/SimplestExample.tsx
// Most basic usage - Just import and use!
// ============================================================================

import React from 'react';
import { View, ScrollView, Text, StyleSheet } from 'react-native';
import {
  // Tier 1 Hooks (Pre-configured)
  useQuickMA,
  useQuickEMA,
  useQuickMACD,
  useQuickRSI,
  useQuickBollinger,
  // Tier 1 Components (Pre-built)
  SimpleLineChart,
  MAChart,
  QuickIndicatorDisplay
} from '@chart/react-native';

const mockCandles = [
  100, 101, 102, 101, 100, 101, 102, 103, 102, 101,
  102, 103, 104, 103, 102, 103, 104, 105, 104, 103
];

/**
 * EXAMPLE 1: Ultra Simple - Just 1 indicator
 */
export const Example1_JustMA = () => {
  const { data, lastValues, loading } = useQuickMA(mockCandles);

  return (
    <View style={styles.container}>
      <Text style={styles.title}>Example 1: Just MA</Text>
      
      {loading ? (
        <Text>Loading...</Text>
      ) : (
        <>
          <QuickIndicatorDisplay 
            name="MA20"
            value={lastValues.current}
            previousValue={lastValues.previous}
          />
          <Text style={styles.info}>
            Trend: {lastValues.trend.toUpperCase()}
          </Text>
        </>
      )}
    </View>
  );
};

/**
 * EXAMPLE 2: Two Indicators
 */
export const Example2_MAandRSI = () => {
  const ma = useQuickMA(mockCandles);
  const rsi = useQuickRSI(mockCandles);

  return (
    <ScrollView style={styles.container}>
      <Text style={styles.title}>Example 2: MA + RSI</Text>
      
      <QuickIndicatorDisplay 
        name="MA20"
        value={ma.lastValues.current}
        color="#1f77b4"
      />
      
      <QuickIndicatorDisplay 
        name="RSI14"
        value={rsi.currentLevel.value}
        color={rsi.currentLevel.level === 'overbought' ? '#f44336' : '#4CAF50'}
      />
      
      <Text style={styles.info}>
        RSI Level: {rsi.currentLevel.level.toUpperCase()}
      </Text>
    </ScrollView>
  );
};

/**
 * EXAMPLE 3: With Charts
 */
export const Example3_WithCharts = () => {
  const ma = useQuickMA(mockCandles);
  const rsi = useQuickRSI(mockCandles);

  return (
    <ScrollView style={styles.container}>
      <Text style={styles.title}>Example 3: With Charts</Text>
      
      {/* Price + MA Chart */}
      <MAChart 
        closes={mockCandles}
        maValues={ma.data}
      />
      
      {/* RSI Chart */}
      <View style={{ marginTop: 12 }}>
        <Text style={styles.subtitle}>RSI14 Values</Text>
        <SimpleLineChart 
          data={rsi.data}
          color="#ff7f0e"
          height={200}
        />
      </View>
      
      {/* Indicator Displays */}
      <QuickIndicatorDisplay 
        name="RSI"
        value={rsi.currentLevel.value}
      />
    </ScrollView>
  );
};

/**
 * EXAMPLE 4: Dashboard with All Indicators
 */
export const Example4_FullDashboard = () => {
  const ma = useQuickMA(mockCandles);
  const ema = useQuickEMA(mockCandles);
  const macd = useQuickMACD(mockCandles);
  const rsi = useQuickRSI(mockCandles);
  const bollinger = useQuickBollinger(mockCandles);

  return (
    <ScrollView style={styles.container}>
      <Text style={styles.title}>📊 Trading Dashboard</Text>
      
      {/* Price Chart */}
      <MAChart closes={mockCandles} maValues={ma.data} title="Price Chart" />
      
      {/* Quick Stats */}
      <View style={styles.statsContainer}>
        <Text style={styles.statsTitle}>Quick Stats</Text>
        
        <QuickIndicatorDisplay 
          name="MA20" 
          value={ma.lastValues.current}
        />
        
        <QuickIndicatorDisplay 
          name="EMA12" 
          value={ema.lastValues.current}
        />
        
        <QuickIndicatorDisplay 
          name="RSI14" 
          value={rsi.currentLevel.value}
          color={rsi.currentLevel.level === 'overbought' ? '#f44336' : 
                  rsi.currentLevel.level === 'oversold' ? '#4CAF50' : '#ff7f0e'}
        />
      </View>

      {/* MACD Signal */}
      <View style={[styles.signalBox, 
        macd.currentSignal.signal === 'buy' ? { borderLeftColor: '#4CAF50' } :
        macd.currentSignal.signal === 'sell' ? { borderLeftColor: '#f44336' } :
        { borderLeftColor: '#ff7f0e' }
      ]}>
        <Text style={styles.signalTitle}>MACD Signal</Text>
        <Text style={[styles.signalText,
          macd.currentSignal.signal === 'buy' ? { color: '#4CAF50' } :
          macd.currentSignal.signal === 'sell' ? { color: '#f44336' } :
          { color: '#ff7f0e' }
        ]}>
          {macd.currentSignal.signal.toUpperCase()}
        </Text>
      </View>

      {/* Bollinger Position */}
      <View style={styles.infoBox}>
        <Text style={styles.infoTitle}>Bollinger Bands</Text>
        <Text style={styles.infoText}>
          Price Position: {bollinger.currentBands.position.toUpperCase()}
        </Text>
      </View>
    </ScrollView>
  );
};

const styles = StyleSheet.create({
  container: {
    flex: 1,
    backgroundColor: '#f5f5f5',
    padding: 16
  },
  title: {
    fontSize: 20,
    fontWeight: 'bold',
    marginBottom: 16,
    color: '#333'
  },
  subtitle: {
    fontSize: 14,
    fontWeight: '600',
    color: '#666',
    marginBottom: 8
  },
  info: {
    fontSize: 12,
    color: '#999',
    marginTop: 8
  },
  statsContainer: {
    marginVertical: 16
  },
  statsTitle: {
    fontSize: 14,
    fontWeight: '600',
    marginBottom: 12,
    color: '#333'
  },
  signalBox: {
    padding: 16,
    backgroundColor: '#fff',
    borderRadius: 8,
    borderLeftWidth: 4,
    marginVertical: 12
  },
  signalTitle: {
    fontSize: 12,
    fontWeight: '600',
    color: '#666',
    marginBottom: 4
  },
  signalText: {
    fontSize: 18,
    fontWeight: 'bold'
  },
  infoBox: {
    padding: 12,
    backgroundColor: '#fff',
    borderRadius: 8,
    marginVertical: 8
  },
  infoTitle: {
    fontSize: 12,
    fontWeight: '600',
    color: '#666',
    marginBottom: 4
  },
  infoText: {
    fontSize: 14,
    color: '#333'
  }
});
```

---

## 5. Summary: Tier 1 vs Tier 2

### **Tier 1: Pre-Built (90% use cases) ⭐**

```typescript
// TIER 1: Import & Use Immediately
import { useQuickMA, useQuickRSI, MAChart } from '@chart/react-native';

// Just use - no configuration needed!
const { data, lastValues } = useQuickMA(closes);
const { currentLevel } = useQuickRSI(closes);

<MAChart closes={closes} maValues={data} />
```

**Pros:**
- ✅ Simplest API
- ✅ No configuration needed
- ✅ Standard defaults (MA20, RSI14, MACD 12/26/9)
- ✅ Built-in signal calculations
- ✅ Pre-built UI components
- ✅ 90% of real use cases covered

---

### **Tier 2: Advanced (10% use cases)**

```typescript
// TIER 2: Full customization
import { useMA, useRSI, useIndicators } from '@chart/react-native';

// Full control
const { data, loading } = useMA(closes, {
  period: 50,  // Custom period
  type: 'weighted'  // Custom type
});

const { data: rsi } = useRSI(closes, { period: 20 });
```

**Pros:**
- ✅ Full customization
- ✅ Any parameters
- ✅ Advanced features
- ✅ Direct control

---

## 6. Migration Path: Tier 1 → Tier 2

```typescript
// Start with Tier 1
import { useQuickMA } from '@chart/react-native';
const { data } = useQuickMA(closes);

// Later, migrate to Tier 2 for custom period
import { useMA } from '@chart/react-native';
const { data } = useMA(closes, { period: 50, type: 'exponential' });

// Zero breaking changes!
```

---

## 🎯 Developer Experience

### **Tier 1 - Quickstart (5 minutes)**
```typescript
// 1. Import
import { useQuickMA, MAChart } from '@chart/react-native';

// 2. Use
const ma = useQuickMA(closes);

// 3. Display
<MAChart closes={closes} maValues={ma.data} />
// Done! 🎉
```

### **Tier 2 - Advanced (customize as needed)**
```typescript
// Full control when needed
import { useMA } from '@chart/react-native';
const ma = useMA(closes, { period: 50, type: 'exponential' });
```

---
