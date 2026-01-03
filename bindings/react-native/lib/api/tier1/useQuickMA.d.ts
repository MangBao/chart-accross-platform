export interface UseQuickMAResult {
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
export declare const useQuickMA: (closes: number[]) => UseQuickMAResult;
//# sourceMappingURL=useQuickMA.d.ts.map