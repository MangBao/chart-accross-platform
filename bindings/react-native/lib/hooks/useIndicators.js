"use strict";
var __importDefault = (this && this.__importDefault) || function (mod) {
    return (mod && mod.__esModule) ? mod : { "default": mod };
};
Object.defineProperty(exports, "__esModule", { value: true });
exports.useMultipleIndicators = exports.useDMI = exports.useBollinger = exports.useKDJ = exports.useRSI = exports.useMACD = exports.useWMA = exports.useEMA = exports.useMA = void 0;
const react_1 = require("react");
const index_1 = __importDefault(require("../../index"));
const useMA = (closes, config) => {
    const [data, setData] = (0, react_1.useState)([]);
    const [loading, setLoading] = (0, react_1.useState)(true);
    const [error, setError] = (0, react_1.useState)();
    const [status, setStatus] = (0, react_1.useState)('success');
    (0, react_1.useEffect)(() => {
        if (!closes || closes.length === 0) {
            setData([]);
            setLoading(false);
            return;
        }
        try {
            setLoading(true);
            let result;
            if (config.type === 'simple') {
                result = index_1.default.calculateMA(closes, config.period);
            }
            else if (config.type === 'exponential') {
                result = index_1.default.calculateEMA(closes, config.period);
            }
            else {
                result = index_1.default.calculateMA(closes, config.period);
            }
            setData(result);
            setStatus('success');
            setError(undefined);
        }
        catch (err) {
            setError(err instanceof Error ? err.message : 'Unknown error');
            setStatus('error');
            setData([]);
        }
        finally {
            setLoading(false);
        }
    }, [closes, config.period, config.type]);
    return { data, loading, error, status };
};
exports.useMA = useMA;
const useEMA = (closes, config) => {
    const [data, setData] = (0, react_1.useState)([]);
    const [loading, setLoading] = (0, react_1.useState)(true);
    const [error, setError] = (0, react_1.useState)();
    const [status, setStatus] = (0, react_1.useState)('success');
    (0, react_1.useEffect)(() => {
        if (!closes || closes.length === 0) {
            setData([]);
            setLoading(false);
            return;
        }
        try {
            setLoading(true);
            const result = index_1.default.calculateEMA(closes, config.period);
            setData(result);
            setStatus('success');
            setError(undefined);
        }
        catch (err) {
            setError(err instanceof Error ? err.message : 'Unknown error');
            setStatus('error');
            setData([]);
        }
        finally {
            setLoading(false);
        }
    }, [closes, config.period]);
    return { data, loading, error, status };
};
exports.useEMA = useEMA;
const useWMA = (closes, config) => {
    return (0, exports.useMA)(closes, { period: config.period, type: 'simple' });
};
exports.useWMA = useWMA;
const useMACD = (closes, config) => {
    const [macd, setMacd] = (0, react_1.useState)([]);
    const [signal, setSignal] = (0, react_1.useState)([]);
    const [histogram, setHistogram] = (0, react_1.useState)([]);
    const [loading, setLoading] = (0, react_1.useState)(true);
    const [error, setError] = (0, react_1.useState)();
    const [status, setStatus] = (0, react_1.useState)('success');
    (0, react_1.useEffect)(() => {
        if (!closes || closes.length === 0) {
            setMacd([]);
            setSignal([]);
            setHistogram([]);
            setLoading(false);
            return;
        }
        try {
            setLoading(true);
            const result = index_1.default.calculateMACD(closes, config.fast, config.slow, config.signal);
            setMacd(result.macd);
            setSignal(result.signal);
            setHistogram(result.histogram);
            setStatus('success');
            setError(undefined);
        }
        catch (err) {
            setError(err instanceof Error ? err.message : 'Unknown error');
            setStatus('error');
            setMacd([]);
            setSignal([]);
            setHistogram([]);
        }
        finally {
            setLoading(false);
        }
    }, [closes, config.fast, config.slow, config.signal]);
    return { macd, signal, histogram, loading, error, status };
};
exports.useMACD = useMACD;
const useRSI = (closes, config) => {
    const [data, setData] = (0, react_1.useState)([]);
    const [loading, setLoading] = (0, react_1.useState)(true);
    const [error, setError] = (0, react_1.useState)();
    const [status, setStatus] = (0, react_1.useState)('success');
    (0, react_1.useEffect)(() => {
        if (!closes || closes.length === 0) {
            setData([]);
            setLoading(false);
            return;
        }
        try {
            setLoading(true);
            const result = index_1.default.calculateRSI(closes, config.period);
            setData(result);
            setStatus('success');
            setError(undefined);
        }
        catch (err) {
            setError(err instanceof Error ? err.message : 'Unknown error');
            setStatus('error');
            setData([]);
        }
        finally {
            setLoading(false);
        }
    }, [closes, config.period]);
    return { data, loading, error, status };
};
exports.useRSI = useRSI;
const useKDJ = (candleData, config) => {
    const [k, setK] = (0, react_1.useState)([]);
    const [d, setD] = (0, react_1.useState)([]);
    const [j, setJ] = (0, react_1.useState)([]);
    const [loading, setLoading] = (0, react_1.useState)(true);
    const [error, setError] = (0, react_1.useState)();
    const [status, setStatus] = (0, react_1.useState)('success');
    (0, react_1.useEffect)(() => {
        if (!candleData || candleData.length === 0) {
            setK([]);
            setD([]);
            setJ([]);
            setLoading(false);
            return;
        }
        try {
            setLoading(true);
            const highs = candleData.map(c => c.high);
            const lows = candleData.map(c => c.low);
            const closes = candleData.map(c => c.close);
            const result = index_1.default.calculateKDJ(highs, lows, closes, config.n, config.m1, config.m2);
            setK(result.k);
            setD(result.d);
            setJ(result.j);
            setStatus('success');
            setError(undefined);
        }
        catch (err) {
            setError(err instanceof Error ? err.message : 'Unknown error');
            setStatus('error');
            setK([]);
            setD([]);
            setJ([]);
        }
        finally {
            setLoading(false);
        }
    }, [candleData, config.n, config.m1, config.m2]);
    return { k, d, j, loading, error, status };
};
exports.useKDJ = useKDJ;
const useBollinger = (closes, config) => {
    const [upper, setUpper] = (0, react_1.useState)([]);
    const [middle, setMiddle] = (0, react_1.useState)([]);
    const [lower, setLower] = (0, react_1.useState)([]);
    const [loading, setLoading] = (0, react_1.useState)(true);
    const [error, setError] = (0, react_1.useState)();
    const [status, setStatus] = (0, react_1.useState)('success');
    (0, react_1.useEffect)(() => {
        if (!closes || closes.length === 0) {
            setUpper([]);
            setMiddle([]);
            setLower([]);
            setLoading(false);
            return;
        }
        try {
            setLoading(true);
            const result = index_1.default.calculateBOLL(closes, config.period, config.k);
            setUpper(result.upper);
            setMiddle(result.middle);
            setLower(result.lower);
            setStatus('success');
            setError(undefined);
        }
        catch (err) {
            setError(err instanceof Error ? err.message : 'Unknown error');
            setStatus('error');
            setUpper([]);
            setMiddle([]);
            setLower([]);
        }
        finally {
            setLoading(false);
        }
    }, [closes, config.period, config.k]);
    return { upper, middle, lower, loading, error, status };
};
exports.useBollinger = useBollinger;
const useDMI = (candleData, config) => {
    const [pdi, setPdi] = (0, react_1.useState)([]);
    const [mdi, setMdi] = (0, react_1.useState)([]);
    const [adx, setAdx] = (0, react_1.useState)([]);
    const [adxr, setAdxr] = (0, react_1.useState)([]);
    const [loading, setLoading] = (0, react_1.useState)(true);
    const [error, setError] = (0, react_1.useState)();
    const [status, setStatus] = (0, react_1.useState)('success');
    (0, react_1.useEffect)(() => {
        if (!candleData || candleData.length === 0) {
            setPdi([]);
            setMdi([]);
            setAdx([]);
            setAdxr([]);
            setLoading(false);
            return;
        }
        try {
            setLoading(true);
            const opens = candleData.map(c => c.open);
            const highs = candleData.map(c => c.high);
            const lows = candleData.map(c => c.low);
            const closes = candleData.map(c => c.close);
            const result = index_1.default.calculateDMI(opens, highs, lows, closes, config.period);
            setPdi(result.pdi);
            setMdi(result.mdi);
            setAdx(result.adx);
            setAdxr(result.adxr);
            setStatus('success');
            setError(undefined);
        }
        catch (err) {
            setError(err instanceof Error ? err.message : 'Unknown error');
            setStatus('error');
            setPdi([]);
            setMdi([]);
            setAdx([]);
            setAdxr([]);
        }
        finally {
            setLoading(false);
        }
    }, [candleData, config.period]);
    return { pdi, mdi, adx, adxr, loading, error, status };
};
exports.useDMI = useDMI;
const useMultipleIndicators = (closes, configs) => {
    const ma = configs.ma ? (0, exports.useMA)(closes, configs.ma) : null;
    const ema = configs.ema ? (0, exports.useEMA)(closes, configs.ema) : null;
    const macd = configs.macd ? (0, exports.useMACD)(closes, configs.macd) : null;
    const rsi = configs.rsi ? (0, exports.useRSI)(closes, configs.rsi) : null;
    const bollinger = configs.bollinger ? (0, exports.useBollinger)(closes, configs.bollinger) : null;
    return {
        ma,
        ema,
        macd,
        rsi,
        bollinger,
        loading: ma?.loading || ema?.loading || macd?.loading || rsi?.loading || bollinger?.loading || false
    };
};
exports.useMultipleIndicators = useMultipleIndicators;
//# sourceMappingURL=useIndicators.js.map