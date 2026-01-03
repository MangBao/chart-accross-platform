// ============================================================================
// 📄 bindings/react-native/src/api/tier1/useQuickMACD.ts
// Tier 1 API: MACD (Standard settings)
// ============================================================================

import { useMACD } from '../../hooks/useIndicators';

export interface UseQuickMACDResult {
  macd: (number | null)[];
  signal: (number | null)[];
  histogram: (number | null)[];
  loading: boolean;
  error?: string;
  currentSignal: {
    macdValue: number | null;
    signalValue: number | null;
    histogramValue: number | null;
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
export const useQuickMACD = (closes: number[]): UseQuickMACDResult => {
  const { macd, signal, histogram, loading, status, error } = useMACD(closes, {
    fast: 12,
    slow: 26,
    signal: 9
  });

  // Calculate trade signal
  const validMacd = macd.filter(v => v !== null && Number.isFinite(v)) as number[];
  const validSignal = signal.filter(v => v !== null && Number.isFinite(v)) as number[];
  const validHist = histogram.filter(v => v !== null && Number.isFinite(v)) as number[];

  const currentSignal = {
    macdValue: validMacd.length > 0 ? validMacd[validMacd.length - 1] : null,
    signalValue: validSignal.length > 0 ? validSignal[validSignal.length - 1] : null,
    histogramValue: validHist.length > 0 ? validHist[validHist.length - 1] : null,
    signal: ((): 'buy' | 'sell' | 'neutral' => {
      if (validMacd.length === 0 || validSignal.length === 0 || validHist.length === 0) {
        return 'neutral';
      }
      const h = validHist[validHist.length - 1];
      const m = validMacd[validMacd.length - 1];
      const s = validSignal[validSignal.length - 1];
      return m > s && h > 0 ? 'buy' : m < s && h < 0 ? 'sell' : 'neutral';
    })()
  };

  return { macd, signal, histogram, loading, error, currentSignal, status };
};

