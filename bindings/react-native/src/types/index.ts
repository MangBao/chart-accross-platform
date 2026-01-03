// ============================================================================
// 📄 bindings/react-native/src/types/index.ts
// Type definitions for Chart Library React Native API
// ============================================================================

export interface CandleData {
  open: number;
  high: number;
  low: number;
  close: number;
  volume?: number;
  timestamp?: number;
}

export interface MAResult {
  data: (number | null)[];
  loading: boolean;
  error?: string;
  status: 'success' | 'error';
}

export interface MACDResult {
  macd: (number | null)[];
  signal: (number | null)[];
  histogram: (number | null)[];
  loading: boolean;
  error?: string;
  status: 'success' | 'error';
}

export interface KDJResult {
  k: (number | null)[];
  d: (number | null)[];
  j: (number | null)[];
  loading: boolean;
  error?: string;
  status: 'success' | 'error';
}

export interface BOLLResult {
  upper: (number | null)[];
  middle: (number | null)[];
  lower: (number | null)[];
  loading: boolean;
  error?: string;
  status: 'success' | 'error';
}

export interface DMIResult {
  pdi: (number | null)[];
  mdi: (number | null)[];
  adx: (number | null)[];
  adxr: (number | null)[];
  loading: boolean;
  error?: string;
  status: 'success' | 'error';
}

