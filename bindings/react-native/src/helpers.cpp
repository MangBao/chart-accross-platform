// ============================================================================
// 📄 bindings/react-native/src/helpers.cpp
// Mục đích: Helper functions implementation for JS <-> C++ type conversion
// ============================================================================

#include "helpers.h"
#include <cmath>

using namespace facebook;

namespace chart {
  namespace reactnative {
    namespace helpers {
      
      // ======================================================================
      // Convert JavaScript Array to C++ vector<double>
      // ======================================================================
      std::vector<double> jsArrayToVector(jsi::Runtime& runtime, const jsi::Value& array) {
        if (!array.isObject()) {
          throw jsi::JSError(runtime, "Expected array");
        }
        
        jsi::Object obj = array.asObject(runtime);
        if (!obj.isArray(runtime)) {
          throw jsi::JSError(runtime, "Expected array");
        }
        
        jsi::Array jsArray = obj.getArray(runtime);
        size_t length = jsArray.length(runtime);
        
        std::vector<double> result;
        result.reserve(length);
        
        for (size_t i = 0; i < length; i++) {
          jsi::Value element = jsArray.getValueAtIndex(runtime, i);
          if (element.isNumber()) {
            result.push_back(element.asNumber());
          } else if (element.isNull() || (element.isNumber() && std::isnan(element.asNumber()))) {
            result.push_back(std::nan(""));
          } else {
            throw jsi::JSError(runtime, "Array element must be a number");
          }
        }
        
        return result;
      }
      
      // ======================================================================
      // Convert C++ vector<double> to JavaScript Array
      // ======================================================================
      jsi::Array vectorToJSArray(jsi::Runtime& runtime, const std::vector<double>& vec) {
        jsi::Array result = jsi::Array(runtime, vec.size());
        
        for (size_t i = 0; i < vec.size(); i++) {
          if (std::isnan(vec[i])) {
            result.setValueAtIndex(runtime, i, jsi::Value::null());
          } else {
            result.setValueAtIndex(runtime, i, jsi::Value(vec[i]));
          }
        }
        
        return result;
      }
      
      // ======================================================================
      // Convert MACDResult to JavaScript Object
      // ======================================================================
      jsi::Object macdResultToJSObject(jsi::Runtime& runtime, const common::MACDResult& result) {
        jsi::Object obj = jsi::Object(runtime);
        obj.setProperty(runtime, "macd", vectorToJSArray(runtime, result.macd));
        obj.setProperty(runtime, "signal", vectorToJSArray(runtime, result.signal));
        obj.setProperty(runtime, "histogram", vectorToJSArray(runtime, result.histogram));
        return obj;
      }
      
      // ======================================================================
      // Convert BollingerResult to JavaScript Object
      // ======================================================================
      jsi::Object bollingerResultToJSObject(jsi::Runtime& runtime, const common::BollingerResult& result) {
        jsi::Object obj = jsi::Object(runtime);
        obj.setProperty(runtime, "upper", vectorToJSArray(runtime, result.upper));
        obj.setProperty(runtime, "mid", vectorToJSArray(runtime, result.mid));
        obj.setProperty(runtime, "lower", vectorToJSArray(runtime, result.lower));
        return obj;
      }
      
      // ======================================================================
      // Convert KDJResult to JavaScript Object
      // ======================================================================
      jsi::Object kdjResultToJSObject(jsi::Runtime& runtime, const common::KDJResult& result) {
        jsi::Object obj = jsi::Object(runtime);
        obj.setProperty(runtime, "k", vectorToJSArray(runtime, result.k));
        obj.setProperty(runtime, "d", vectorToJSArray(runtime, result.d));
        obj.setProperty(runtime, "j", vectorToJSArray(runtime, result.j));
        return obj;
      }
      
      // ======================================================================
      // Convert DMIResult to JavaScript Object
      // ======================================================================
      jsi::Object dmiResultToJSObject(jsi::Runtime& runtime, const common::DMIResult& result) {
        jsi::Object obj = jsi::Object(runtime);
        obj.setProperty(runtime, "plusDI", vectorToJSArray(runtime, result.plusDI));
        obj.setProperty(runtime, "minusDI", vectorToJSArray(runtime, result.minusDI));
        obj.setProperty(runtime, "adx", vectorToJSArray(runtime, result.adx));
        return obj;
      }
      
      // ======================================================================
      // Convert IchimokuResult to JavaScript Object
      // ======================================================================
      jsi::Object ichimokuResultToJSObject(jsi::Runtime& runtime, const common::IchimokuResult& result) {
        jsi::Object obj = jsi::Object(runtime);
        obj.setProperty(runtime, "tenkan", vectorToJSArray(runtime, result.tenkan));
        obj.setProperty(runtime, "kijun", vectorToJSArray(runtime, result.kijun));
        obj.setProperty(runtime, "senkouA", vectorToJSArray(runtime, result.senkouA));
        obj.setProperty(runtime, "senkouB", vectorToJSArray(runtime, result.senkouB));
        obj.setProperty(runtime, "chikou", vectorToJSArray(runtime, result.chikou));
        return obj;
      }
      
      // ======================================================================
      // Convert StochasticResult to JavaScript Object
      // ======================================================================
      jsi::Object stochasticResultToJSObject(jsi::Runtime& runtime, const common::StochasticResult& result) {
        jsi::Object obj = jsi::Object(runtime);
        obj.setProperty(runtime, "k", vectorToJSArray(runtime, result.k));
        obj.setProperty(runtime, "d", vectorToJSArray(runtime, result.d));
        return obj;
      }
      
    } // namespace helpers
  } // namespace reactnative
} // namespace chart

