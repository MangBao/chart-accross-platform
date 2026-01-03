// ============================================================================
// 📄 bindings/react-native/src/api/tier1/useQuickBollinger.ts
// Tier 1 API: Bollinger Bands
// ============================================================================

import { useBollinger } from '../../hooks/useIndicators';

export interface UseQuickBollingerResult {
  upper: (number | null)[];
  middle: (number | null)[];
  lower: (number | null)[];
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
export const useQuickBollinger = (closes: number[]): UseQuickBollingerResult => {
  const { upper, middle, lower, loading, status, error } = useBollinger(closes, {
    period: 20,
    k: 2.0
  });

  const validUpper = upper.filter(v => v !== null && Number.isFinite(v)) as number[];
  const validMiddle = middle.filter(v => v !== null && Number.isFinite(v)) as number[];
  const validLower = lower.filter(v => v !== null && Number.isFinite(v)) as number[];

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

