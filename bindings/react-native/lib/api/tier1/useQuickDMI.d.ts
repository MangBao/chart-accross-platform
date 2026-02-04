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
export declare const useQuickDMI: (candleData: CandleData[]) => UseQuickDMIResult;
//# sourceMappingURL=useQuickDMI.d.ts.map