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
export declare const useQuickKDJ: (candleData: CandleData[]) => UseQuickKDJResult;
//# sourceMappingURL=useQuickKDJ.d.ts.map