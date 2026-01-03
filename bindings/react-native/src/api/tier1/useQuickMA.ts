// ============================================================================
// 📄 bindings/react-native/src/api/tier1/useQuickMA.ts
// Tier 1 API: Simple Moving Average
// Usage: const { data, loading, error } = useQuickMA(closes);
// ============================================================================

import { useMA } from '../../hooks/useIndicators';

export interface UseQuickMAResult {
  data: (number | null)[];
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
export const useQuickMA = (closes: number[]): UseQuickMAResult => {
  const { data, loading, status, error } = useMA(closes, {
    period: 20,
    type: 'simple'
  });

  // Calculate trend
  const validData = data.filter(v => v !== null && Number.isFinite(v)) as number[];
  const lastValues = {
    current: validData.length > 0 ? validData[validData.length - 1] : null,
    previous: validData.length > 1 ? validData[validData.length - 2] : null,
    trend: ((): 'up' | 'down' | 'flat' => {
      if (validData.length < 2) return 'flat';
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
  };
};

