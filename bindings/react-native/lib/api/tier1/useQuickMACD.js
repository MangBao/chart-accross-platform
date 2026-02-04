"use strict";
Object.defineProperty(exports, "__esModule", { value: true });
exports.useQuickMACD = void 0;
const useIndicators_1 = require("../../hooks/useIndicators");
const useQuickMACD = (closes) => {
    const { macd, signal, histogram, loading, status, error } = (0, useIndicators_1.useMACD)(closes, {
        fast: 12,
        slow: 26,
        signal: 9
    });
    const validMacd = macd.filter(v => v !== null && Number.isFinite(v));
    const validSignal = signal.filter(v => v !== null && Number.isFinite(v));
    const validHist = histogram.filter(v => v !== null && Number.isFinite(v));
    const currentSignal = {
        macdValue: validMacd.length > 0 ? validMacd[validMacd.length - 1] : null,
        signalValue: validSignal.length > 0 ? validSignal[validSignal.length - 1] : null,
        histogramValue: validHist.length > 0 ? validHist[validHist.length - 1] : null,
        signal: (() => {
            if (validMacd.length === 0 || validSignal.length === 0 || validHist.length === 0) {
                return 'neutral';
            }
            const h = validHist[validHist.length - 1];
            const m = validMacd[validMacd.length - 1];
            const s = validSignal[validSignal.length - 1];
            return m > s && h > 0 ? 'buy' : m < s && h < 0 ? 'sell' : 'neutral';
        })()
    };
    return { macd, signal, histogram, loading, error, currentSignal, status };
};
exports.useQuickMACD = useQuickMACD;
//# sourceMappingURL=useQuickMACD.js.map