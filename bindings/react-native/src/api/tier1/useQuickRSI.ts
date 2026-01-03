// ============================================================================
// 📄 bindings/react-native/src/api/tier1/useQuickRSI.ts
// Tier 1 API: RSI (Relative Strength Index)
// ============================================================================

import { useRSI } from '../../hooks/useIndicators';

export interface UseQuickRSIResult {
  data: (number | null)[];
  loading: boolean;
  error?: string;
  currentLevel: {
    value: number | null;
    level: 'overbought' | 'oversold' | 'neutral';
  };
  status: 'success' | 'error';
}

/**
 * Quick RSI Hook - Standard RSI14
 * 
 * @param closes - Array of close prices
 * @returns { data, loading, error, currentLevel, status }
 */
export const useQuickRSI = (closes: number[]): UseQuickRSIResult => {
  const { data, loading, status, error } = useRSI(closes, { period: 14 });

  const validData = data.filter(v => v !== null && Number.isFinite(v)) as number[];
  const value = validData.length > 0 ? validData[validData.length - 1] : null;

  const currentLevel = {
    value,
    level: (value === null ? 'neutral' : value > 70 ? 'overbought' : value < 30 ? 'oversold' : 'neutral') as 'overbought' | 'oversold' | 'neutral'
  };

  return { data, loading, error, currentLevel, status };
};

