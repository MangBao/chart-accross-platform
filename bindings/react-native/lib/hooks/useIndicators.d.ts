import type { CandleData, MACDResult, KDJResult, BOLLResult, DMIResult } from '../types';
export interface MAConfig {
    period: number;
    type: 'simple' | 'exponential' | 'weighted';
}
export declare const useMA: (closes: number[], config: MAConfig) => {
    data: (number | null)[];
    loading: boolean;
    error: string | undefined;
    status: "success" | "error";
};
export interface EMAConfig {
    period: number;
    type: 'exponential';
}
export declare const useEMA: (closes: number[], config: EMAConfig) => {
    data: (number | null)[];
    loading: boolean;
    error: string | undefined;
    status: "success" | "error";
};
export interface WMAConfig {
    period: number;
    type: 'weighted';
}
export declare const useWMA: (closes: number[], config: WMAConfig) => {
    data: (number | null)[];
    loading: boolean;
    error: string | undefined;
    status: "success" | "error";
};
export interface MACDConfig {
    fast: number;
    slow: number;
    signal: number;
}
export declare const useMACD: (closes: number[], config: MACDConfig) => MACDResult;
export interface RSIConfig {
    period: number;
}
export declare const useRSI: (closes: number[], config: RSIConfig) => {
    data: (number | null)[];
    loading: boolean;
    error: string | undefined;
    status: "success" | "error";
};
export interface KDJConfig {
    n: number;
    m1: number;
    m2: number;
}
export declare const useKDJ: (candleData: CandleData[], config: KDJConfig) => KDJResult;
export interface BollingerConfig {
    period: number;
    k: number;
}
export declare const useBollinger: (closes: number[], config: BollingerConfig) => BOLLResult;
export interface DMIConfig {
    period: number;
}
export declare const useDMI: (candleData: CandleData[], config: DMIConfig) => DMIResult;
export declare const useMultipleIndicators: (closes: number[], configs: {
    ma?: MAConfig;
    ema?: EMAConfig;
    macd?: MACDConfig;
    rsi?: RSIConfig;
    bollinger?: BollingerConfig;
}) => {
    ma: {
        data: (number | null)[];
        loading: boolean;
        error: string | undefined;
        status: "success" | "error";
    } | null;
    ema: {
        data: (number | null)[];
        loading: boolean;
        error: string | undefined;
        status: "success" | "error";
    } | null;
    macd: MACDResult | null;
    rsi: {
        data: (number | null)[];
        loading: boolean;
        error: string | undefined;
        status: "success" | "error";
    } | null;
    bollinger: BOLLResult | null;
    loading: boolean;
};
//# sourceMappingURL=useIndicators.d.ts.map