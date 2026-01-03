"use strict";
Object.defineProperty(exports, "__esModule", { value: true });
exports.useQuickKDJ = void 0;
const useIndicators_1 = require("../../hooks/useIndicators");
const useQuickKDJ = (candleData) => {
    const { k, d, j, loading, status, error } = (0, useIndicators_1.useKDJ)(candleData, {
        n: 9,
        m1: 3,
        m2: 3
    });
    const validK = k.filter(v => v !== null && Number.isFinite(v));
    const validD = d.filter(v => v !== null && Number.isFinite(v));
    const validJ = j.filter(v => v !== null && Number.isFinite(v));
    const currentValues = {
        k: validK.length > 0 ? validK[validK.length - 1] : null,
        d: validD.length > 0 ? validD[validD.length - 1] : null,
        j: validJ.length > 0 ? validJ[validJ.length - 1] : null,
        signal: (() => {
            if (validK.length === 0 || validD.length === 0)
                return 'neutral';
            const kVal = validK[validK.length - 1];
            const dVal = validD[validD.length - 1];
            return kVal > dVal && kVal < 80 ? 'buy' : kVal < dVal && kVal > 20 ? 'sell' : 'neutral';
        })()
    };
    return { k, d, j, loading, error, currentValues, status };
};
exports.useQuickKDJ = useQuickKDJ;
//# sourceMappingURL=useQuickKDJ.js.map