// ============================================================================
// 📄 bindings/react-native/src/api/tier1/useQuickEMA.ts
// Tier 1 API: Exponential Moving Average
// ============================================================================

import { useEMA } from '../../hooks/useIndicators';

export interface UseQuickEMAResult {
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
 * Quick EMA Hook - No configuration needed
 * 
 * Default: EMA12 (fast EMA, commonly used with EMA26)
 * 
 * @param closes - Array of close prices
 * @returns { data, loading, error, lastValues, status }
 */
export const useQuickEMA = (closes: number[]): UseQuickEMAResult => {
  const { data, loading, status, error } = useEMA(closes, {
    period: 12,
    type: 'exponential'
  });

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

  return { data, loading, error, lastValues, status };
};

