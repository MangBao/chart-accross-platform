// ============================================================================
// 📄 bindings/react-native/index.d.ts
// Mục đích: TypeScript types & exports cho React Native
// ============================================================================

declare const ChartLibrary: {
  calculateMA(closes: number[], period: number): (number | null)[];
  calculateEMA(closes: number[], period: number): (number | null)[];
  
  calculateMACD(
    closes: number[],
    fast: number,
    slow: number,
    signal: number
  ): {
    macd: (number | null)[];
    signal: (number | null)[];
    histogram: (number | null)[];
  };
  
  calculateRSI(closes: number[], period: number): (number | null)[];
  
  calculateKDJ(
    highs: number[],
    lows: number[],
    closes: number[],
    n: number,
    m1: number,
    m2: number
  ): {
    k: (number | null)[];
    d: (number | null)[];
    j: (number | null)[];
  };
  
  calculateBOLL(
    closes: number[],
    period: number,
    k: number
  ): {
    upper: (number | null)[];
    middle: (number | null)[];
    lower: (number | null)[];
  };
  
  calculateDMI(
    opens: number[],
    highs: number[],
    lows: number[],
    closes: number[],
    period: number
  ): {
    pdi: (number | null)[];
    mdi: (number | null)[];
    adx: (number | null)[];
    adxr: (number | null)[];
  };
};

export default ChartLibrary;

// Usage in React Native:
// import ChartLibrary from 'chart-library-native'
// const ma = ChartLibrary.calculateMA([10, 11, 12, 13], 2);
// const macd = ChartLibrary.calculateMACD(closes, 12, 26, 9);

