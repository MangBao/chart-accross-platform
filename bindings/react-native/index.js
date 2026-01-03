// ============================================================================
// 📄 bindings/react-native/index.js
// Mục đích: JavaScript entry point for React Native package
// ============================================================================

// Check if ChartLibrary is available (JSI module)
// This is registered by installChartLibrary() in jsi_bindings.cpp
let ChartLibrary = global.ChartLibrary;

if (!ChartLibrary) {
  console.warn(
    'ChartLibrary: JSI module not found. ' +
    'Make sure you have properly installed and linked the native module. ' +
    'Call installChartLibrary(runtime) in your native code.'
  );
  
  // Provide a stub object to prevent crashes
  ChartLibrary = {
    calculateMA: () => { throw new Error('ChartLibrary not initialized'); },
    calculateEMA: () => { throw new Error('ChartLibrary not initialized'); },
    calculateMACD: () => { throw new Error('ChartLibrary not initialized'); },
    calculateRSI: () => { throw new Error('ChartLibrary not initialized'); },
    calculateKDJ: () => { throw new Error('ChartLibrary not initialized'); },
    calculateBOLL: () => { throw new Error('ChartLibrary not initialized'); },
    calculateDMI: () => { throw new Error('ChartLibrary not initialized'); },
  };
}

// Export all indicator functions
// These directly call the JSI functions registered by installChartLibrary()
export default {
  // Moving Averages
  calculateMA: (closes, period) => {
    if (!ChartLibrary.calculateMA) {
      throw new Error('calculateMA is not available. Make sure native module is properly installed.');
    }
    return ChartLibrary.calculateMA(closes, period);
  },
  
  calculateEMA: (closes, period) => {
    if (!ChartLibrary.calculateEMA) {
      throw new Error('calculateEMA is not available. Make sure native module is properly installed.');
    }
    return ChartLibrary.calculateEMA(closes, period);
  },
  
  // MACD
  calculateMACD: (closes, fastPeriod = 12, slowPeriod = 26, signalPeriod = 9) => {
    if (!ChartLibrary.calculateMACD) {
      throw new Error('calculateMACD is not available. Make sure native module is properly installed.');
    }
    return ChartLibrary.calculateMACD(closes, fastPeriod, slowPeriod, signalPeriod);
  },
  
  // RSI
  calculateRSI: (closes, period = 14) => {
    if (!ChartLibrary.calculateRSI) {
      throw new Error('calculateRSI is not available. Make sure native module is properly installed.');
    }
    return ChartLibrary.calculateRSI(closes, period);
  },
  
  // KDJ
  calculateKDJ: (highs, lows, closes, n = 9, m1 = 3, m2 = 3) => {
    if (!ChartLibrary.calculateKDJ) {
      throw new Error('calculateKDJ is not available. Make sure native module is properly installed.');
    }
    return ChartLibrary.calculateKDJ(highs, lows, closes, n, m1, m2);
  },
  
  // Bollinger Bands
  calculateBOLL: (closes, period = 20, k = 2.0) => {
    if (!ChartLibrary.calculateBOLL) {
      throw new Error('calculateBOLL is not available. Make sure native module is properly installed.');
    }
    return ChartLibrary.calculateBOLL(closes, period, k);
  },
  
  // DMI (requires opens, highs, lows, closes)
  calculateDMI: (opens, highs, lows, closes, period = 14) => {
    if (!ChartLibrary.calculateDMI) {
      throw new Error('calculateDMI is not available. Make sure native module is properly installed.');
    }
    return ChartLibrary.calculateDMI(opens, highs, lows, closes, period);
  }
};
