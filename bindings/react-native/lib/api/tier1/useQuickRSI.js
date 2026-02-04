"use strict";
Object.defineProperty(exports, "__esModule", { value: true });
exports.useQuickRSI = void 0;
const useIndicators_1 = require("../../hooks/useIndicators");
const useQuickRSI = (closes) => {
    const { data, loading, status, error } = (0, useIndicators_1.useRSI)(closes, { period: 14 });
    const validData = data.filter(v => v !== null && Number.isFinite(v));
    const value = validData.length > 0 ? validData[validData.length - 1] : null;
    const currentLevel = {
        value,
        level: (value === null ? 'neutral' : value > 70 ? 'overbought' : value < 30 ? 'oversold' : 'neutral')
    };
    return { data, loading, error, currentLevel, status };
};
exports.useQuickRSI = useQuickRSI;
//# sourceMappingURL=useQuickRSI.js.map