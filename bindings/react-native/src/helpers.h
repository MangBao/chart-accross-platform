// ============================================================================
// 📄 bindings/react-native/src/helpers.h
// Mục đích: Helper functions for JS <-> C++ type conversion
// ============================================================================

#ifndef HELPERS_H
#define HELPERS_H

#include <jsi/jsi.h>
#include <vector>
#include "../../core/indicators/indicators.h"
#include "../../core/common/types.h"

using namespace facebook;

namespace chart {
  namespace reactnative {
    namespace helpers {
      
      // ======================================================================
      // Convert JavaScript Array to C++ vector<double>
      // ======================================================================
      std::vector<double> jsArrayToVector(jsi::Runtime& runtime, const jsi::Value& array);
      
      // ======================================================================
      // Convert C++ vector<double> to JavaScript Array
      // ======================================================================
      jsi::Array vectorToJSArray(jsi::Runtime& runtime, const std::vector<double>& vec);
      
      // ======================================================================
      // Convert MACDResult to JavaScript Object
      // ======================================================================
      jsi::Object macdResultToJSObject(jsi::Runtime& runtime, const common::MACDResult& result);
      
      // ======================================================================
      // Convert BollingerResult to JavaScript Object
      // ======================================================================
      jsi::Object bollingerResultToJSObject(jsi::Runtime& runtime, const common::BollingerResult& result);
      
      // ======================================================================
      // Convert KDJResult to JavaScript Object
      // ======================================================================
      jsi::Object kdjResultToJSObject(jsi::Runtime& runtime, const common::KDJResult& result);
      
      // ======================================================================
      // Convert DMIResult to JavaScript Object
      // ======================================================================
      jsi::Object dmiResultToJSObject(jsi::Runtime& runtime, const common::DMIResult& result);
      
      // ======================================================================
      // Convert IchimokuResult to JavaScript Object
      // ======================================================================
      jsi::Object ichimokuResultToJSObject(jsi::Runtime& runtime, const common::IchimokuResult& result);
      
      // ======================================================================
      // Convert StochasticResult to JavaScript Object
      // ======================================================================
      jsi::Object stochasticResultToJSObject(jsi::Runtime& runtime, const common::StochasticResult& result);
      
    } // namespace helpers
  } // namespace reactnative
} // namespace chart

#endif // HELPERS_H

