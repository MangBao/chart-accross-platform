import React from 'react';
interface QuickIndicatorDisplayProps {
    name: string;
    value: number | null;
    previousValue?: number | null;
    decimals?: number;
    color?: string;
    status?: 'success' | 'error';
    error?: string;
}
export declare const QuickIndicatorDisplay: React.FC<QuickIndicatorDisplayProps>;
export {};
//# sourceMappingURL=QuickIndicatorDisplay.d.ts.map