"use strict";
Object.defineProperty(exports, "__esModule", { value: true });
exports.useQuickDMI = void 0;
const useIndicators_1 = require("../../hooks/useIndicators");
const useQuickDMI = (candleData) => {
    const { pdi, mdi, adx, adxr, loading, status, error } = (0, useIndicators_1.useDMI)(candleData, {
        period: 14
    });
    const validPDI = pdi.filter(v => v !== null && Number.isFinite(v));
    const validMDI = mdi.filter(v => v !== null && Number.isFinite(v));
    const validADX = adx.filter(v => v !== null && Number.isFinite(v));
    const pdiVal = validPDI.length > 0 ? validPDI[validPDI.length - 1] : null;
    const mdiVal = validMDI.length > 0 ? validMDI[validMDI.length - 1] : null;
    const adxVal = validADX.length > 0 ? validADX[validADX.length - 1] : null;
    const currentTrend = {
        pdi: pdiVal,
        mdi: mdiVal,
        adx: adxVal,
        direction: (() => {
            if (pdiVal === null || mdiVal === null)
                return 'no_trend';
            return pdiVal > mdiVal ? 'uptrend' : mdiVal > pdiVal ? 'downtrend' : 'no_trend';
        })(),
        strength: (() => {
            if (adxVal === null)
                return 'weak';
            return adxVal > 25 ? 'strong' : adxVal > 20 ? 'moderate' : 'weak';
        })()
    };
    return { pdi, mdi, adx, adxr, loading, error, currentTrend, status };
};
exports.useQuickDMI = useQuickDMI;
//# sourceMappingURL=useQuickDMI.js.map