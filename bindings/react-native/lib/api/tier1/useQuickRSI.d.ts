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
export declare const useQuickRSI: (closes: number[]) => UseQuickRSIResult;
//# sourceMappingURL=useQuickRSI.d.ts.map