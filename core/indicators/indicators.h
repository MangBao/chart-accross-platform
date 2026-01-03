// ============================================================================
// 📄 core/indicators/indicators.h
// Mục đích: Khai báo tất cả indicator functions
// ============================================================================

#ifndef INDICATORS_H
#define INDICATORS_H

#include <vector>
#include "../common/types.h"

namespace chart {
  namespace indicators {
    
    // ========== MOVING AVERAGE (MA) ==========
    // Tính toán Simple Moving Average
    // 
    // Input:
    //   - closes: vector<double> - Giá đóng cửa [10.5, 11.2, 10.8, ...]
    //   - period: int - Khoảng thời gian (e.g., 5, 10, 20)
    //
    // Output:
    //   - vector<double> - Giá trị MA [NaN, NaN, NaN, NaN, 10.94, ...]
    //                     (NaN = không đủ dữ liệu)
    //
    // Example:
    //   auto closes = {10, 11, 12, 11, 10, 11, 12, 13};
    //   auto ma = calculateMA(closes, 3);
    //   // Result: [NaN, NaN, 11, 11.33, 11, 10.67, 11, 12]
    //                (needs 3 candles minimum)
    
    std::vector<double> calculateMA(
      const std::vector<double>& closes,
      int period
    );
    
    
    // ========== EXPONENTIAL MOVING AVERAGE (EMA) ==========
    // Weighted moving average - gives more weight to recent data
    //
    // Formula:
    //   EMA = (Price - EMA_prev) * k + EMA_prev
    //   where k = 2 / (period + 1)
    //
    // Input:
    //   - closes: vector<double>
    //   - period: int (e.g., 12, 26)
    //
    // Output:
    //   - vector<double>
    
    std::vector<double> calculateEMA(
      const std::vector<double>& closes,
      int period
    );
    
    
    // ========== WEIGHTED MOVING AVERAGE (WMA) ==========
    // Each data point weighted by position (recent = more weight)
    //
    // Formula:
    //   WMA = (P1*1 + P2*2 + ... + Pn*n) / (1+2+...+n)
    
    std::vector<double> calculateWMA(
      const std::vector<double>& closes,
      int period
    );
    
    
    // ========== MACD (Moving Average Convergence Divergence) ==========
    // MACD = Fast EMA - Slow EMA
    // Signal = EMA of MACD
    // Histogram = MACD - Signal
    //
    // Input:
    //   - closes: vector<double>
    //   - fastPeriod: int (default 12)
    //   - slowPeriod: int (default 26)
    //   - signalPeriod: int (default 9)
    //
    // Output:
    //   - MACDResult with macd, signal, histogram vectors
    
    common::MACDResult calculateMACD(
      const std::vector<double>& closes,
      int fastPeriod = 12,
      int slowPeriod = 26,
      int signalPeriod = 9
    );
    
    
    // ========== RSI (Relative Strength Index) ==========
    // RSI = 100 - (100 / (1 + RS))
    // RS = Average Gain / Average Loss
    //
    // Input:
    //   - closes: vector<double>
    //   - period: int (default 14)
    //
    // Output:
    //   - vector<double> - RSI values (0-100)
    
    std::vector<double> calculateRSI(
      const std::vector<double>& closes,
      int period = 14
    );
    
    
    // ========== KDJ (Stochastic Oscillator) ==========
    // K = %K smoothed
    // D = MA of K
    // J = 3*K - 2*D
    //
    // Input:
    //   - highs: vector<double> - High prices
    //   - lows: vector<double> - Low prices
    //   - closes: vector<double> - Close prices
    //   - period: int (default 9)
    //   - kSmooth: int (default 3) - Smoothing period for K
    //   - dSmooth: int (default 3) - Smoothing period for D
    //
    // Output:
    //   - KDJResult with k, d, j vectors
    
    common::KDJResult calculateKDJ(
      const std::vector<double>& highs,
      const std::vector<double>& lows,
      const std::vector<double>& closes,
      int period = 9,
      int kSmooth = 3,
      int dSmooth = 3
    );
    
    
    // ========== BOLLINGER BANDS (BOLL) ==========
    // Upper = SMA + (multiplier * stdDev)
    // Middle = SMA
    // Lower = SMA - (multiplier * stdDev)
    //
    // Input:
    //   - closes: vector<double>
    //   - period: int (default 20)
    //   - multiplier: double (default 2.0) - Standard deviation multiplier
    //
    // Output:
    //   - BollingerResult with upper, mid, lower vectors
    
    common::BollingerResult calculateBollinger(
      const std::vector<double>& closes,
      int period = 20,
      double multiplier = 2.0
    );
    
    
    // ========== DMI (Directional Movement Index) ==========
    // +DI, -DI, ADX
    //
    // Input:
    //   - highs: vector<double> - High prices
    //   - lows: vector<double> - Low prices
    //   - closes: vector<double> - Close prices
    //   - period: int (default 14)
    //
    // Output:
    //   - DMIResult with plusDI, minusDI, adx vectors
    
    common::DMIResult calculateDMI(
      const std::vector<double>& highs,
      const std::vector<double>& lows,
      const std::vector<double>& closes,
      int period = 14
    );
    
    
    // ========== OBV (On-Balance Volume) ==========
    // Cumulative volume indicator
    // OBV = OBV_prev + Volume (if close > prev_close)
    //     = OBV_prev - Volume (if close < prev_close)
    //     = OBV_prev (if close == prev_close)
    //
    // Input:
    //   - closes: vector<double> - Close prices
    //   - volumes: vector<double> - Volume data
    //
    // Output:
    //   - vector<double> - OBV values
    
    std::vector<double> calculateOBV(
      const std::vector<double>& closes,
      const std::vector<double>& volumes
    );
    
    
    // ========== CCI (Commodity Channel Index) ==========
    // CCI = (Typical Price - SMA) / (0.015 * Mean Deviation)
    // Typical Price = (High + Low + Close) / 3
    //
    // Input:
    //   - highs: vector<double> - High prices
    //   - lows: vector<double> - Low prices
    //   - closes: vector<double> - Close prices
    //   - period: int (default 20)
    //
    // Output:
    //   - vector<double> - CCI values
    
    std::vector<double> calculateCCI(
      const std::vector<double>& highs,
      const std::vector<double>& lows,
      const std::vector<double>& closes,
      int period = 20
    );
    
    
    // ========== ATR (Average True Range) ==========
    // Measures market volatility
    // TR = max(High-Low, |High-PrevClose|, |Low-PrevClose|)
    // ATR = Moving Average of TR
    //
    // Input:
    //   - highs: vector<double> - High prices
    //   - lows: vector<double> - Low prices
    //   - closes: vector<double> - Close prices
    //   - period: int (default 14)
    //
    // Output:
    //   - vector<double> - ATR values
    
    std::vector<double> calculateATR(
      const std::vector<double>& highs,
      const std::vector<double>& lows,
      const std::vector<double>& closes,
      int period = 14
    );
    
    
    // ========== WILLIAMS %R ==========
    // Williams %R = (Highest High - Close) / (Highest High - Lowest Low) * -100
    //
    // Input:
    //   - highs: vector<double> - High prices
    //   - lows: vector<double> - Low prices
    //   - closes: vector<double> - Close prices
    //   - period: int (default 14)
    //
    // Output:
    //   - vector<double> - Williams %R values (-100 to 0)
    
    std::vector<double> calculateWilliamsR(
      const std::vector<double>& highs,
      const std::vector<double>& lows,
      const std::vector<double>& closes,
      int period = 14
    );
    
    
    // ========== ROC (Rate of Change) ==========
    // ROC = ((Close - Close[n periods ago]) / Close[n periods ago]) * 100
    //
    // Input:
    //   - closes: vector<double> - Close prices
    //   - period: int (default 12)
    //
    // Output:
    //   - vector<double> - ROC values (percentage)
    
    std::vector<double> calculateROC(
      const std::vector<double>& closes,
      int period = 12
    );
    
    
    // ========== MFI (Money Flow Index) ==========
    // Similar to RSI but uses volume
    // MFI = 100 - (100 / (1 + Money Flow Ratio))
    // Money Flow Ratio = Positive Money Flow / Negative Money Flow
    //
    // Input:
    //   - highs: vector<double> - High prices
    //   - lows: vector<double> - Low prices
    //   - closes: vector<double> - Close prices
    //   - volumes: vector<double> - Volume data
    //   - period: int (default 14)
    //
    // Output:
    //   - vector<double> - MFI values (0-100)
    
    std::vector<double> calculateMFI(
      const std::vector<double>& highs,
      const std::vector<double>& lows,
      const std::vector<double>& closes,
      const std::vector<double>& volumes,
      int period = 14
    );
    
    
    // ========== SAR (Parabolic SAR) ==========
    // Stop and Reverse indicator
    // SAR = SAR_prev + AF * (EP - SAR_prev)
    // AF = Acceleration Factor (starts at 0.02, increases by 0.02 each time EP is reached)
    // EP = Extreme Point (highest high in uptrend, lowest low in downtrend)
    //
    // Input:
    //   - highs: vector<double> - High prices
    //   - lows: vector<double> - Low prices
    //   - closes: vector<double> - Close prices
    //   - acceleration: double (default 0.02) - Initial acceleration factor
    //   - maximum: double (default 0.2) - Maximum acceleration factor
    //
    // Output:
    //   - vector<double> - SAR values
    
    std::vector<double> calculateSAR(
      const std::vector<double>& highs,
      const std::vector<double>& lows,
      const std::vector<double>& closes,
      double acceleration = 0.02,
      double maximum = 0.2
    );
    
    
    // ========== ICHIMOKU CLOUD ==========
    // Comprehensive trend-following indicator
    // Tenkan-sen = (Highest High + Lowest Low) / 2 (period 9)
    // Kijun-sen = (Highest High + Lowest Low) / 2 (period 26)
    // Senkou Span A = (Tenkan + Kijun) / 2 (shifted 26 periods forward)
    // Senkou Span B = (Highest High + Lowest Low) / 2 (period 52, shifted 26 periods forward)
    // Chikou Span = Close (shifted 26 periods backward)
    //
    // Input:
    //   - highs: vector<double> - High prices
    //   - lows: vector<double> - Low prices
    //   - closes: vector<double> - Close prices
    //   - tenkanPeriod: int (default 9)
    //   - kijunPeriod: int (default 26)
    //   - senkouBPeriod: int (default 52)
    //
    // Output:
    //   - IchimokuResult with all 5 lines
    
    common::IchimokuResult calculateIchimoku(
      const std::vector<double>& highs,
      const std::vector<double>& lows,
      const std::vector<double>& closes,
      int tenkanPeriod = 9,
      int kijunPeriod = 26,
      int senkouBPeriod = 52
    );
    
    
    // ========== STOCHASTIC OSCILLATOR ==========
    // %K = ((Close - Lowest Low) / (Highest High - Lowest Low)) * 100
    // %D = Moving Average of %K
    //
    // Input:
    //   - highs: vector<double> - High prices
    //   - lows: vector<double> - Low prices
    //   - closes: vector<double> - Close prices
    //   - kPeriod: int (default 14) - Period for %K
    //   - dPeriod: int (default 3) - Period for %D smoothing
    //
    // Output:
    //   - StochasticResult with k and d vectors
    
    common::StochasticResult calculateStochastic(
      const std::vector<double>& highs,
      const std::vector<double>& lows,
      const std::vector<double>& closes,
      int kPeriod = 14,
      int dPeriod = 3
    );
    
    
    // ========== MOMENTUM ==========
    // Momentum = Close - Close[n periods ago]
    //
    // Input:
    //   - closes: vector<double> - Close prices
    //   - period: int (default 10)
    //
    // Output:
    //   - vector<double> - Momentum values
    
    std::vector<double> calculateMomentum(
      const std::vector<double>& closes,
      int period = 10
    );
    
    
    // ========== VOLUME MA (Volume Moving Average) ==========
    // Simple Moving Average of Volume
    //
    // Input:
    //   - volumes: vector<double> - Volume data
    //   - period: int (default 20)
    //
    // Output:
    //   - vector<double> - Volume MA values
    
    std::vector<double> calculateVolumeMA(
      const std::vector<double>& volumes,
      int period = 20
    );
    
    
    // ========== ADX (Average Directional Index) Standalone ==========
    // ADX measures trend strength (0-100)
    // This is a standalone version that only returns ADX values
    //
    // Input:
    //   - highs: vector<double> - High prices
    //   - lows: vector<double> - Low prices
    //   - closes: vector<double> - Close prices
    //   - period: int (default 14)
    //
    // Output:
    //   - vector<double> - ADX values (0-100)
    
    std::vector<double> calculateADX(
      const std::vector<double>& highs,
      const std::vector<double>& lows,
      const std::vector<double>& closes,
      int period = 14
    );
    
    
  } // namespace indicators
} // namespace chart

#endif // INDICATORS_H

