// ============================================================================
// 📄 bindings/react-native/src/api/tier1/components/QuickIndicatorDisplay.tsx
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
    value !== null && previousValue !== null && previousValue !== undefined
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

