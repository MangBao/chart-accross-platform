// ============================================================================
// 📄 bindings/react-native/src/api/tier1/useQuickDMI.ts
// Tier 1 API: DMI (Directional Movement Index)
// ============================================================================

import { useDMI } from '../../hooks/useIndicators';
import type { CandleData } from '../../types';

export interface UseQuickDMIResult {
  pdi: (number | null)[];
  mdi: (number | null)[];
  adx: (number | null)[];
  adxr: (number | null)[];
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
export const useQuickDMI = (candleData: CandleData[]): UseQuickDMIResult => {
  const { pdi, mdi, adx, adxr, loading, status, error } = useDMI(candleData, {
    period: 14
  });

  const validPDI = pdi.filter(v => v !== null && Number.isFinite(v)) as number[];
  const validMDI = mdi.filter(v => v !== null && Number.isFinite(v)) as number[];
  const validADX = adx.filter(v => v !== null && Number.isFinite(v)) as number[];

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

