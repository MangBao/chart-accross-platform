// ============================================================================
// 📄 bindings/react-native/example.js
// Example usage of Chart Library in React Native
// ============================================================================

import React, { useEffect, useState } from 'react';
import { View, Text, StyleSheet } from 'react-native';
import ChartNative from './index';

const ChartExample = () => {
  const [maResult, setMaResult] = useState(null);
  const [macdResult, setMacdResult] = useState(null);
  const [rsiResult, setRsiResult] = useState(null);

  useEffect(() => {
    // Sample price data
    const closes = [
      100.0, 100.5, 101.0, 100.8, 100.2,
      100.5, 101.2, 101.5, 101.0, 100.9,
      101.5, 102.0, 101.8, 101.2, 101.0,
      101.5, 102.2, 102.5, 102.0, 101.8
    ];

    const highs = closes.map(c => c + 0.5);
    const lows = closes.map(c => c - 0.5);
    const volumes = closes.map(() => 1000000);

    try {
      // Example 1: Calculate Moving Average
      const ma = ChartNative.calculateMA(closes, 5);
      setMaResult(ma);
      console.log('MA(5):', ma);

      // Example 2: Calculate MACD
      const macd = ChartNative.calculateMACD(closes, 12, 26, 9);
      setMacdResult(macd);
      console.log('MACD:', macd);
      console.log('MACD Line:', macd.macd);
      console.log('Signal Line:', macd.signal);
      console.log('Histogram:', macd.histogram);

      // Example 3: Calculate RSI
      const rsi = ChartNative.calculateRSI(closes, 14);
      setRsiResult(rsi);
      console.log('RSI(14):', rsi);

      // Example 4: Calculate Bollinger Bands
      const boll = ChartNative.calculateBollinger(closes, 20, 2.0);
      console.log('Bollinger Bands:', boll);
      console.log('Upper Band:', boll.upper);
      console.log('Middle Band:', boll.mid);
      console.log('Lower Band:', boll.lower);

      // Example 5: Calculate KDJ
      const kdj = ChartNative.calculateKDJ(highs, lows, closes, 9, 3, 3);
      console.log('KDJ:', kdj);
      console.log('K Line:', kdj.k);
      console.log('D Line:', kdj.d);
      console.log('J Line:', kdj.j);

      // Example 6: Calculate DMI
      const dmi = ChartNative.calculateDMI(highs, lows, closes, 14);
      console.log('DMI:', dmi);
      console.log('+DI:', dmi.plusDI);
      console.log('-DI:', dmi.minusDI);
      console.log('ADX:', dmi.adx);

      // Example 7: Calculate OBV
      const obv = ChartNative.calculateOBV(closes, volumes);
      console.log('OBV:', obv);

      // Example 8: Calculate CCI
      const cci = ChartNative.calculateCCI(highs, lows, closes, 20);
      console.log('CCI:', cci);

      // Example 9: Calculate ATR
      const atr = ChartNative.calculateATR(highs, lows, closes, 14);
      console.log('ATR:', atr);

    } catch (error) {
      console.error('Error calculating indicators:', error);
    }
  }, []);

  return (
    <View style={styles.container}>
      <Text style={styles.title}>Chart Library Example</Text>
      
      {maResult && (
        <View style={styles.result}>
          <Text style={styles.label}>MA(5):</Text>
          <Text style={styles.value}>
            {maResult.slice(-5).map((v, i) => 
              v !== null ? v.toFixed(2) : 'NaN'
            ).join(', ')}
          </Text>
        </View>
      )}

      {macdResult && (
        <View style={styles.result}>
          <Text style={styles.label}>MACD:</Text>
          <Text style={styles.value}>
            Last MACD: {macdResult.macd[macdResult.macd.length - 1]?.toFixed(4) || 'NaN'}
          </Text>
          <Text style={styles.value}>
            Last Signal: {macdResult.signal[macdResult.signal.length - 1]?.toFixed(4) || 'NaN'}
          </Text>
        </View>
      )}

      {rsiResult && (
        <View style={styles.result}>
          <Text style={styles.label}>RSI(14):</Text>
          <Text style={styles.value}>
            Last RSI: {rsiResult[rsiResult.length - 1]?.toFixed(2) || 'NaN'}
          </Text>
        </View>
      )}
    </View>
  );
};

const styles = StyleSheet.create({
  container: {
    flex: 1,
    padding: 20,
    backgroundColor: '#fff',
  },
  title: {
    fontSize: 24,
    fontWeight: 'bold',
    marginBottom: 20,
  },
  result: {
    marginBottom: 15,
    padding: 10,
    backgroundColor: '#f5f5f5',
    borderRadius: 5,
  },
  label: {
    fontSize: 16,
    fontWeight: 'bold',
    marginBottom: 5,
  },
  value: {
    fontSize: 14,
    color: '#333',
  },
});

export default ChartExample;

