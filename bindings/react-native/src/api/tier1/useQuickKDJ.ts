// ============================================================================
// 📄 bindings/react-native/src/api/tier1/useQuickKDJ.ts
// Tier 1 API: KDJ Stochastic
// ============================================================================

import { useKDJ } from '../../hooks/useIndicators';
import type { CandleData } from '../../types';

export interface UseQuickKDJResult {
  k: (number | null)[];
  d: (number | null)[];
  j: (number | null)[];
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
export const useQuickKDJ = (candleData: CandleData[]): UseQuickKDJResult => {
  const { k, d, j, loading, status, error } = useKDJ(candleData, {
    n: 9,
    m1: 3,
    m2: 3
  });

  const validK = k.filter(v => v !== null && Number.isFinite(v)) as number[];
  const validD = d.filter(v => v !== null && Number.isFinite(v)) as number[];
  const validJ = j.filter(v => v !== null && Number.isFinite(v)) as number[];

  const currentValues = {
    k: validK.length > 0 ? validK[validK.length - 1] : null,
    d: validD.length > 0 ? validD[validD.length - 1] : null,
    j: validJ.length > 0 ? validJ[validJ.length - 1] : null,
    signal: ((): 'buy' | 'sell' | 'neutral' => {
      if (validK.length === 0 || validD.length === 0) return 'neutral';
      const kVal = validK[validK.length - 1];
      const dVal = validD[validD.length - 1];
      return kVal > dVal && kVal < 80 ? 'buy' : kVal < dVal && kVal > 20 ? 'sell' : 'neutral';
    })()
  };

  return { k, d, j, loading, error, currentValues, status };
};

