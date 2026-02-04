// ============================================================================
// 📄 bindings/react-native/src/index.ts
// Main export - Simplified API cho 90% use cases
// ============================================================================

// ========== TIER 1: SIMPLIFIED API (No configuration needed) ==========

export { 
  useQuickMA,
  useQuickEMA,
  useQuickMACD,
  useQuickRSI,
  useQuickKDJ,
  useQuickBollinger,
  useQuickDMI
} from './api/tier1';

export { 
  QuickIndicatorDisplay
} from './api/tier1/components';

// ========== TIER 2: ADVANCED API (Full customization) ==========

export {
  useMA,
  useEMA,
  useWMA,
  useMACD,
  useRSI,
  useKDJ,
  useBollinger,
  useDMI,
  useMultipleIndicators
} from './hooks/useIndicators';

// ========== TYPES ==========

export type { 
  CandleData, 
  MAResult, 
  MACDResult, 
  KDJResult, 
  BOLLResult, 
  DMIResult 
} from './types';

// ========== LOW-LEVEL API (Direct JSI access) ==========

// Re-export the low-level ChartLibrary for advanced users
export { default as ChartLibrary } from '../index';

