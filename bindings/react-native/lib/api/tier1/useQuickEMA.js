"use strict";
Object.defineProperty(exports, "__esModule", { value: true });
exports.useQuickEMA = void 0;
const useIndicators_1 = require("../../hooks/useIndicators");
const useQuickEMA = (closes) => {
    const { data, loading, status, error } = (0, useIndicators_1.useEMA)(closes, {
        period: 12,
        type: 'exponential'
    });
    const validData = data.filter(v => v !== null && Number.isFinite(v));
    const lastValues = {
        current: validData.length > 0 ? validData[validData.length - 1] : null,
        previous: validData.length > 1 ? validData[validData.length - 2] : null,
        trend: (() => {
            if (validData.length < 2)
                return 'flat';
            const curr = validData[validData.length - 1];
            const prev = validData[validData.length - 2];
            return curr > prev ? 'up' : curr < prev ? 'down' : 'flat';
        })()
    };
    return { data, loading, error, lastValues, status };
};
exports.useQuickEMA = useQuickEMA;
//# sourceMappingURL=useQuickEMA.js.map