// ============================================================================
// 📄 bindings/react-native/src/hooks/useIndicators.ts
// Tier 2: Advanced hooks with full customization
// ============================================================================

import { useState, useEffect, useMemo } from 'react';
import ChartLibrary from '../../index';
import type { CandleData, MACDResult, KDJResult, BOLLResult, DMIResult } from '../types';

// ============================================================================
// MA Hook (Tier 2)
// ============================================================================

export interface MAConfig {
  period: number;
  type: 'simple' | 'exponential' | 'weighted';
}

export const useMA = (closes: number[], config: MAConfig) => {
  const [data, setData] = useState<(number | null)[]>([]);
  const [loading, setLoading] = useState(true);
  const [error, setError] = useState<string | undefined>();
  const [status, setStatus] = useState<'success' | 'error'>('success');

  useEffect(() => {
    if (!closes || closes.length === 0) {
      setData([]);
      setLoading(false);
      return;
    }

    try {
      setLoading(true);
      let result: (number | null)[];

      if (config.type === 'simple') {
        result = ChartLibrary.calculateMA(closes, config.period);
      } else if (config.type === 'exponential') {
        result = ChartLibrary.calculateEMA(closes, config.period);
      } else {
        // Weighted - fallback to simple for now
        result = ChartLibrary.calculateMA(closes, config.period);
      }

      setData(result);
      setStatus('success');
      setError(undefined);
    } catch (err) {
      setError(err instanceof Error ? err.message : 'Unknown error');
      setStatus('error');
      setData([]);
    } finally {
      setLoading(false);
    }
  }, [closes, config.period, config.type]);

  return { data, loading, error, status };
};

// ============================================================================
// EMA Hook (Tier 2)
// ============================================================================

export interface EMAConfig {
  period: number;
  type: 'exponential';
}

export const useEMA = (closes: number[], config: EMAConfig) => {
  const [data, setData] = useState<(number | null)[]>([]);
  const [loading, setLoading] = useState(true);
  const [error, setError] = useState<string | undefined>();
  const [status, setStatus] = useState<'success' | 'error'>('success');

  useEffect(() => {
    if (!closes || closes.length === 0) {
      setData([]);
      setLoading(false);
      return;
    }

    try {
      setLoading(true);
      const result = ChartLibrary.calculateEMA(closes, config.period);
      setData(result);
      setStatus('success');
      setError(undefined);
    } catch (err) {
      setError(err instanceof Error ? err.message : 'Unknown error');
      setStatus('error');
      setData([]);
    } finally {
      setLoading(false);
    }
  }, [closes, config.period]);

  return { data, loading, error, status };
};

// ============================================================================
// WMA Hook (Tier 2) - Placeholder
// ============================================================================

export interface WMAConfig {
  period: number;
  type: 'weighted';
}

export const useWMA = (closes: number[], config: WMAConfig) => {
  // WMA not yet in C API, fallback to MA
  return useMA(closes, { period: config.period, type: 'simple' });
};

// ============================================================================
// MACD Hook (Tier 2)
// ============================================================================

export interface MACDConfig {
  fast: number;
  slow: number;
  signal: number;
}

export const useMACD = (closes: number[], config: MACDConfig): MACDResult => {
  const [macd, setMacd] = useState<(number | null)[]>([]);
  const [signal, setSignal] = useState<(number | null)[]>([]);
  const [histogram, setHistogram] = useState<(number | null)[]>([]);
  const [loading, setLoading] = useState(true);
  const [error, setError] = useState<string | undefined>();
  const [status, setStatus] = useState<'success' | 'error'>('success');

  useEffect(() => {
    if (!closes || closes.length === 0) {
      setMacd([]);
      setSignal([]);
      setHistogram([]);
      setLoading(false);
      return;
    }

    try {
      setLoading(true);
      const result = ChartLibrary.calculateMACD(closes, config.fast, config.slow, config.signal);
      setMacd(result.macd);
      setSignal(result.signal);
      setHistogram(result.histogram);
      setStatus('success');
      setError(undefined);
    } catch (err) {
      setError(err instanceof Error ? err.message : 'Unknown error');
      setStatus('error');
      setMacd([]);
      setSignal([]);
      setHistogram([]);
    } finally {
      setLoading(false);
    }
  }, [closes, config.fast, config.slow, config.signal]);

  return { macd, signal, histogram, loading, error, status };
};

// ============================================================================
// RSI Hook (Tier 2)
// ============================================================================

export interface RSIConfig {
  period: number;
}

export const useRSI = (closes: number[], config: RSIConfig) => {
  const [data, setData] = useState<(number | null)[]>([]);
  const [loading, setLoading] = useState(true);
  const [error, setError] = useState<string | undefined>();
  const [status, setStatus] = useState<'success' | 'error'>('success');

  useEffect(() => {
    if (!closes || closes.length === 0) {
      setData([]);
      setLoading(false);
      return;
    }

    try {
      setLoading(true);
      const result = ChartLibrary.calculateRSI(closes, config.period);
      setData(result);
      setStatus('success');
      setError(undefined);
    } catch (err) {
      setError(err instanceof Error ? err.message : 'Unknown error');
      setStatus('error');
      setData([]);
    } finally {
      setLoading(false);
    }
  }, [closes, config.period]);

  return { data, loading, error, status };
};

// ============================================================================
// KDJ Hook (Tier 2)
// ============================================================================

export interface KDJConfig {
  n: number;
  m1: number;
  m2: number;
}

export const useKDJ = (candleData: CandleData[], config: KDJConfig): KDJResult => {
  const [k, setK] = useState<(number | null)[]>([]);
  const [d, setD] = useState<(number | null)[]>([]);
  const [j, setJ] = useState<(number | null)[]>([]);
  const [loading, setLoading] = useState(true);
  const [error, setError] = useState<string | undefined>();
  const [status, setStatus] = useState<'success' | 'error'>('success');

  useEffect(() => {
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

      const result = ChartLibrary.calculateKDJ(highs, lows, closes, config.n, config.m1, config.m2);
      setK(result.k);
      setD(result.d);
      setJ(result.j);
      setStatus('success');
      setError(undefined);
    } catch (err) {
      setError(err instanceof Error ? err.message : 'Unknown error');
      setStatus('error');
      setK([]);
      setD([]);
      setJ([]);
    } finally {
      setLoading(false);
    }
  }, [candleData, config.n, config.m1, config.m2]);

  return { k, d, j, loading, error, status };
};

// ============================================================================
// Bollinger Bands Hook (Tier 2)
// ============================================================================

export interface BollingerConfig {
  period: number;
  k: number;
}

export const useBollinger = (closes: number[], config: BollingerConfig): BOLLResult => {
  const [upper, setUpper] = useState<(number | null)[]>([]);
  const [middle, setMiddle] = useState<(number | null)[]>([]);
  const [lower, setLower] = useState<(number | null)[]>([]);
  const [loading, setLoading] = useState(true);
  const [error, setError] = useState<string | undefined>();
  const [status, setStatus] = useState<'success' | 'error'>('success');

  useEffect(() => {
    if (!closes || closes.length === 0) {
      setUpper([]);
      setMiddle([]);
      setLower([]);
      setLoading(false);
      return;
    }

    try {
      setLoading(true);
      const result = ChartLibrary.calculateBOLL(closes, config.period, config.k);
      setUpper(result.upper);
      setMiddle(result.middle);
      setLower(result.lower);
      setStatus('success');
      setError(undefined);
    } catch (err) {
      setError(err instanceof Error ? err.message : 'Unknown error');
      setStatus('error');
      setUpper([]);
      setMiddle([]);
      setLower([]);
    } finally {
      setLoading(false);
    }
  }, [closes, config.period, config.k]);

  return { upper, middle, lower, loading, error, status };
};

// ============================================================================
// DMI Hook (Tier 2)
// ============================================================================

export interface DMIConfig {
  period: number;
}

export const useDMI = (candleData: CandleData[], config: DMIConfig): DMIResult => {
  const [pdi, setPdi] = useState<(number | null)[]>([]);
  const [mdi, setMdi] = useState<(number | null)[]>([]);
  const [adx, setAdx] = useState<(number | null)[]>([]);
  const [adxr, setAdxr] = useState<(number | null)[]>([]);
  const [loading, setLoading] = useState(true);
  const [error, setError] = useState<string | undefined>();
  const [status, setStatus] = useState<'success' | 'error'>('success');

  useEffect(() => {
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

      const result = ChartLibrary.calculateDMI(opens, highs, lows, closes, config.period);
      setPdi(result.pdi);
      setMdi(result.mdi);
      setAdx(result.adx);
      setAdxr(result.adxr);
      setStatus('success');
      setError(undefined);
    } catch (err) {
      setError(err instanceof Error ? err.message : 'Unknown error');
      setStatus('error');
      setPdi([]);
      setMdi([]);
      setAdx([]);
      setAdxr([]);
    } finally {
      setLoading(false);
    }
  }, [candleData, config.period]);

  return { pdi, mdi, adx, adxr, loading, error, status };
};

// ============================================================================
// Multiple Indicators Hook (Tier 2)
// ============================================================================

export const useMultipleIndicators = (
  closes: number[],
  configs: {
    ma?: MAConfig;
    ema?: EMAConfig;
    macd?: MACDConfig;
    rsi?: RSIConfig;
    bollinger?: BollingerConfig;
  }
) => {
  const ma = configs.ma ? useMA(closes, configs.ma) : null;
  const ema = configs.ema ? useEMA(closes, configs.ema) : null;
  const macd = configs.macd ? useMACD(closes, configs.macd) : null;
  const rsi = configs.rsi ? useRSI(closes, configs.rsi) : null;
  const bollinger = configs.bollinger ? useBollinger(closes, configs.bollinger) : null;

  return {
    ma,
    ema,
    macd,
    rsi,
    bollinger,
    loading: ma?.loading || ema?.loading || macd?.loading || rsi?.loading || bollinger?.loading || false
  };
};

