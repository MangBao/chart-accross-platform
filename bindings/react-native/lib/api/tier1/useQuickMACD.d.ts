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
export declare const useQuickMACD: (closes: number[]) => UseQuickMACDResult;
//# sourceMappingURL=useQuickMACD.d.ts.map