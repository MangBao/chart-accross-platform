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
export declare const useQuickBollinger: (closes: number[]) => UseQuickBollingerResult;
//# sourceMappingURL=useQuickBollinger.d.ts.map