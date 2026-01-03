// ============================================================================
// 📄 bindings/react-native/example-expo.js
// Example usage với Expo Development Build
// ============================================================================

import React, { useEffect, useState } from 'react';
import { View, Text, StyleSheet, ScrollView, ActivityIndicator } from 'react-native';
import ChartNative from './index';

/**
 * ⚠️ LƯU Ý: Component này chỉ hoạt động với Expo Development Build
 * Không hoạt động với Expo Go
 */
const ChartExampleExpo = () => {
  const [loading, setLoading] = useState(true);
  const [error, setError] = useState(null);
  const [results, setResults] = useState({});

  useEffect(() => {
    const calculateIndicators = async () => {
      try {
        // Kiểm tra ChartNative có available không
        if (!global.ChartNative) {
          throw new Error(
            'ChartNative không available. ' +
            'Bạn đang dùng Expo Go? Hãy chuyển sang Expo Development Build. ' +
            'Xem EXPO_SETUP.md để biết cách setup.'
          );
        }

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

        // Calculate indicators
        const ma = ChartNative.calculateMA(closes, 5);
        const ema = ChartNative.calculateEMA(closes, 12);
        const macd = ChartNative.calculateMACD(closes, 12, 26, 9);
        const rsi = ChartNative.calculateRSI(closes, 14);
        const boll = ChartNative.calculateBollinger(closes, 20, 2.0);

        setResults({
          ma: ma,
          ema: ema,
          macd: macd,
          rsi: rsi,
          boll: boll,
        });

        setLoading(false);
      } catch (err) {
        console.error('Error calculating indicators:', err);
        setError(err.message);
        setLoading(false);
      }
    };

    calculateIndicators();
  }, []);

  if (loading) {
    return (
      <View style={styles.container}>
        <ActivityIndicator size="large" color="#007AFF" />
        <Text style={styles.loadingText}>Calculating indicators...</Text>
      </View>
    );
  }

  if (error) {
    return (
      <View style={styles.container}>
        <Text style={styles.errorTitle}>❌ Error</Text>
        <Text style={styles.errorText}>{error}</Text>
        <Text style={styles.helpText}>
          {'\n'}💡 Tip: Nếu bạn đang dùng Expo Go, hãy chuyển sang Expo Development Build.
          {'\n'}Xem file EXPO_SETUP.md để biết cách setup.
        </Text>
      </View>
    );
  }

  return (
    <ScrollView style={styles.container}>
      <Text style={styles.title}>📊 Chart Library - Expo Example</Text>
      <Text style={styles.subtitle}>
        ✅ Đang chạy với Expo Development Build
      </Text>

      {/* MA Results */}
      {results.ma && (
        <View style={styles.resultCard}>
          <Text style={styles.cardTitle}>Moving Average (MA5)</Text>
          <Text style={styles.cardValue}>
            Last 5 values:{' '}
            {results.ma
              .slice(-5)
              .map((v) => (v !== null ? v.toFixed(2) : 'NaN'))
              .join(', ')}
          </Text>
        </View>
      )}

      {/* EMA Results */}
      {results.ema && (
        <View style={styles.resultCard}>
          <Text style={styles.cardTitle}>Exponential MA (EMA12)</Text>
          <Text style={styles.cardValue}>
            Last value: {results.ema[results.ema.length - 1]?.toFixed(2) || 'NaN'}
          </Text>
        </View>
      )}

      {/* MACD Results */}
      {results.macd && (
        <View style={styles.resultCard}>
          <Text style={styles.cardTitle}>MACD (12, 26, 9)</Text>
          <Text style={styles.cardValue}>
            MACD: {results.macd.macd[results.macd.macd.length - 1]?.toFixed(4) || 'NaN'}
          </Text>
          <Text style={styles.cardValue}>
            Signal: {results.macd.signal[results.macd.signal.length - 1]?.toFixed(4) || 'NaN'}
          </Text>
          <Text style={styles.cardValue}>
            Histogram: {results.macd.histogram[results.macd.histogram.length - 1]?.toFixed(4) || 'NaN'}
          </Text>
        </View>
      )}

      {/* RSI Results */}
      {results.rsi && (
        <View style={styles.resultCard}>
          <Text style={styles.cardTitle}>RSI (14)</Text>
          <Text style={styles.cardValue}>
            Last RSI: {results.rsi[results.rsi.length - 1]?.toFixed(2) || 'NaN'}
          </Text>
          <Text style={styles.cardNote}>
            {results.rsi[results.rsi.length - 1] > 70
              ? '⚠️ Overbought (>70)'
              : results.rsi[results.rsi.length - 1] < 30
              ? '⚠️ Oversold (<30)'
              : '✓ Normal'}
          </Text>
        </View>
      )}

      {/* Bollinger Bands Results */}
      {results.boll && (
        <View style={styles.resultCard}>
          <Text style={styles.cardTitle}>Bollinger Bands (20, 2.0)</Text>
          <Text style={styles.cardValue}>
            Upper: {results.boll.upper[results.boll.upper.length - 1]?.toFixed(2) || 'NaN'}
          </Text>
          <Text style={styles.cardValue}>
            Middle: {results.boll.mid[results.boll.mid.length - 1]?.toFixed(2) || 'NaN'}
          </Text>
          <Text style={styles.cardValue}>
            Lower: {results.boll.lower[results.boll.lower.length - 1]?.toFixed(2) || 'NaN'}
          </Text>
        </View>
      )}

      <View style={styles.infoCard}>
        <Text style={styles.infoTitle}>ℹ️ Performance</Text>
        <Text style={styles.infoText}>
          • JSI Bridge: ~1000x faster than JavaScript{'\n'}
          • Memory efficient với pre-allocated vectors{'\n'}
          • Support 10,000+ candles
        </Text>
      </View>
    </ScrollView>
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
    marginBottom: 5,
    color: '#333',
  },
  subtitle: {
    fontSize: 14,
    color: '#007AFF',
    marginBottom: 20,
  },
  loadingText: {
    marginTop: 10,
    fontSize: 16,
    color: '#666',
  },
  errorTitle: {
    fontSize: 20,
    fontWeight: 'bold',
    color: '#FF3B30',
    marginBottom: 10,
  },
  errorText: {
    fontSize: 14,
    color: '#FF3B30',
    marginBottom: 10,
  },
  helpText: {
    fontSize: 12,
    color: '#666',
    lineHeight: 18,
  },
  resultCard: {
    backgroundColor: '#f5f5f5',
    padding: 15,
    borderRadius: 10,
    marginBottom: 15,
  },
  cardTitle: {
    fontSize: 16,
    fontWeight: 'bold',
    marginBottom: 8,
    color: '#333',
  },
  cardValue: {
    fontSize: 14,
    color: '#666',
    marginBottom: 4,
  },
  cardNote: {
    fontSize: 12,
    color: '#007AFF',
    marginTop: 5,
    fontStyle: 'italic',
  },
  infoCard: {
    backgroundColor: '#E3F2FD',
    padding: 15,
    borderRadius: 10,
    marginTop: 10,
    marginBottom: 20,
  },
  infoTitle: {
    fontSize: 16,
    fontWeight: 'bold',
    marginBottom: 8,
    color: '#1976D2',
  },
  infoText: {
    fontSize: 12,
    color: '#424242',
    lineHeight: 18,
  },
});

export default ChartExampleExpo;

