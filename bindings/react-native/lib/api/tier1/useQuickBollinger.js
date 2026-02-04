"use strict";
Object.defineProperty(exports, "__esModule", { value: true });
exports.useQuickBollinger = void 0;
const useIndicators_1 = require("../../hooks/useIndicators");
const useQuickBollinger = (closes) => {
    const { upper, middle, lower, loading, status, error } = (0, useIndicators_1.useBollinger)(closes, {
        period: 20,
        k: 2.0
    });
    const validUpper = upper.filter(v => v !== null && Number.isFinite(v));
    const validMiddle = middle.filter(v => v !== null && Number.isFinite(v));
    const validLower = lower.filter(v => v !== null && Number.isFinite(v));
    const u = validUpper.length > 0 ? validUpper[validUpper.length - 1] : null;
    const m = validMiddle.length > 0 ? validMiddle[validMiddle.length - 1] : null;
    const l = validLower.length > 0 ? validLower[validLower.length - 1] : null;
    const price = closes.length > 0 ? closes[closes.length - 1] : null;
    const currentBands = {
        upper: u,
        middle: m,
        lower: l,
        price,
        position: (() => {
            if (u === null || l === null || price === null)
                return 'within';
            return price > u ? 'above' : price < l ? 'below' : 'within';
        })()
    };
    return { upper, middle, lower, loading, error, currentBands, status };
};
exports.useQuickBollinger = useQuickBollinger;
//# sourceMappingURL=useQuickBollinger.js.map