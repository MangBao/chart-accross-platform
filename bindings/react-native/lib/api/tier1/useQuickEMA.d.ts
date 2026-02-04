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
export declare const useQuickEMA: (closes: number[]) => UseQuickEMAResult;
//# sourceMappingURL=useQuickEMA.d.ts.map