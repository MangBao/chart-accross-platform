// ============================================================================
// 📄 bindings/react-native/src/ChartModule.cpp
// Mục đích: JSI Bridge Module Implementation for React Native
// ============================================================================

#include "ChartModule.h"
#include "helpers.h"
#include "../../core/indicators/indicators.h"
#include <stdexcept>

using namespace facebook;

namespace chart {
  namespace reactnative {
    
    // ========================================================================
    // Install the module into JSI runtime
    // ========================================================================
    void ChartModule::install(jsi::Runtime& runtime) {
      auto chartModule = std::make_shared<ChartModule>();
      auto object = jsi::Object::createFromHostObject(runtime, chartModule);
      runtime.global().setProperty(runtime, "ChartNative", std::move(object));
    }
    
    // ========================================================================
    // Get property handler - maps JavaScript function calls to C++ functions
    // ========================================================================
    jsi::Value ChartModule::get(jsi::Runtime& runtime, const jsi::PropNameID& name) {
      std::string propName = name.utf8(runtime);
      
      // ========== MOVING AVERAGES ==========
      if (propName == "calculateMA") {
        return jsi::Function::createFromHostFunction(
          runtime,
          name,
          2,  // 2 parameters: closes, period
          [](jsi::Runtime& rt, const jsi::Value* args, size_t count) -> jsi::Value {
            if (count < 2) {
              throw jsi::JSError(rt, "calculateMA requires 2 arguments: closes, period");
            }
            
            auto closes = helpers::jsArrayToVector(rt, args[0]);
            int period = static_cast<int>(args[1].asNumber());
            
            auto result = indicators::calculateMA(closes, period);
            return helpers::vectorToJSArray(rt, result);
          }
        );
      }
      
      if (propName == "calculateEMA") {
        return jsi::Function::createFromHostFunction(
          runtime,
          name,
          2,
          [](jsi::Runtime& rt, const jsi::Value* args, size_t count) -> jsi::Value {
            if (count < 2) {
              throw jsi::JSError(rt, "calculateEMA requires 2 arguments: closes, period");
            }
            
            auto closes = helpers::jsArrayToVector(rt, args[0]);
            int period = static_cast<int>(args[1].asNumber());
            
            auto result = indicators::calculateEMA(closes, period);
            return helpers::vectorToJSArray(rt, result);
          }
        );
      }
      
      // ========== MACD ==========
      if (propName == "calculateMACD") {
        return jsi::Function::createFromHostFunction(
          runtime,
          name,
          4,  // closes, fastPeriod, slowPeriod, signalPeriod
          [](jsi::Runtime& rt, const jsi::Value* args, size_t count) -> jsi::Value {
            if (count < 1) {
              throw jsi::JSError(rt, "calculateMACD requires at least 1 argument: closes");
            }
            
            auto closes = helpers::jsArrayToVector(rt, args[0]);
            int fastPeriod = count > 1 ? static_cast<int>(args[1].asNumber()) : 12;
            int slowPeriod = count > 2 ? static_cast<int>(args[2].asNumber()) : 26;
            int signalPeriod = count > 3 ? static_cast<int>(args[3].asNumber()) : 9;
            
            auto result = indicators::calculateMACD(closes, fastPeriod, slowPeriod, signalPeriod);
            return helpers::macdResultToJSObject(rt, result);
          }
        );
      }
      
      // ========== RSI ==========
      if (propName == "calculateRSI") {
        return jsi::Function::createFromHostFunction(
          runtime,
          name,
          2,
          [](jsi::Runtime& rt, const jsi::Value* args, size_t count) -> jsi::Value {
            if (count < 1) {
              throw jsi::JSError(rt, "calculateRSI requires at least 1 argument: closes");
            }
            
            auto closes = helpers::jsArrayToVector(rt, args[0]);
            int period = count > 1 ? static_cast<int>(args[1].asNumber()) : 14;
            
            auto result = indicators::calculateRSI(closes, period);
            return helpers::vectorToJSArray(rt, result);
          }
        );
      }
      
      // ========== KDJ ==========
      if (propName == "calculateKDJ") {
        return jsi::Function::createFromHostFunction(
          runtime,
          name,
          6,  // highs, lows, closes, period, kSmooth, dSmooth
          [](jsi::Runtime& rt, const jsi::Value* args, size_t count) -> jsi::Value {
            if (count < 3) {
              throw jsi::JSError(rt, "calculateKDJ requires at least 3 arguments: highs, lows, closes");
            }
            
            auto highs = helpers::jsArrayToVector(rt, args[0]);
            auto lows = helpers::jsArrayToVector(rt, args[1]);
            auto closes = helpers::jsArrayToVector(rt, args[2]);
            int period = count > 3 ? static_cast<int>(args[3].asNumber()) : 9;
            int kSmooth = count > 4 ? static_cast<int>(args[4].asNumber()) : 3;
            int dSmooth = count > 5 ? static_cast<int>(args[5].asNumber()) : 3;
            
            auto result = indicators::calculateKDJ(highs, lows, closes, period, kSmooth, dSmooth);
            return helpers::kdjResultToJSObject(rt, result);
          }
        );
      }
      
      // ========== BOLLINGER BANDS ==========
      if (propName == "calculateBollinger") {
        return jsi::Function::createFromHostFunction(
          runtime,
          name,
          3,  // closes, period, multiplier
          [](jsi::Runtime& rt, const jsi::Value* args, size_t count) -> jsi::Value {
            if (count < 1) {
              throw jsi::JSError(rt, "calculateBollinger requires at least 1 argument: closes");
            }
            
            auto closes = helpers::jsArrayToVector(rt, args[0]);
            int period = count > 1 ? static_cast<int>(args[1].asNumber()) : 20;
            double multiplier = count > 2 ? args[2].asNumber() : 2.0;
            
            auto result = indicators::calculateBollinger(closes, period, multiplier);
            return helpers::bollingerResultToJSObject(rt, result);
          }
        );
      }
      
      // ========== DMI ==========
      if (propName == "calculateDMI") {
        return jsi::Function::createFromHostFunction(
          runtime,
          name,
          4,  // highs, lows, closes, period
          [](jsi::Runtime& rt, const jsi::Value* args, size_t count) -> jsi::Value {
            if (count < 3) {
              throw jsi::JSError(rt, "calculateDMI requires at least 3 arguments: highs, lows, closes");
            }
            
            auto highs = helpers::jsArrayToVector(rt, args[0]);
            auto lows = helpers::jsArrayToVector(rt, args[1]);
            auto closes = helpers::jsArrayToVector(rt, args[2]);
            int period = count > 3 ? static_cast<int>(args[3].asNumber()) : 14;
            
            auto result = indicators::calculateDMI(highs, lows, closes, period);
            return helpers::dmiResultToJSObject(rt, result);
          }
        );
      }
      
      // ========== OBV ==========
      if (propName == "calculateOBV") {
        return jsi::Function::createFromHostFunction(
          runtime,
          name,
          2,  // closes, volumes
          [](jsi::Runtime& rt, const jsi::Value* args, size_t count) -> jsi::Value {
            if (count < 2) {
              throw jsi::JSError(rt, "calculateOBV requires 2 arguments: closes, volumes");
            }
            
            auto closes = helpers::jsArrayToVector(rt, args[0]);
            auto volumes = helpers::jsArrayToVector(rt, args[1]);
            
            auto result = indicators::calculateOBV(closes, volumes);
            return helpers::vectorToJSArray(rt, result);
          }
        );
      }
      
      // ========== CCI ==========
      if (propName == "calculateCCI") {
        return jsi::Function::createFromHostFunction(
          runtime,
          name,
          4,  // highs, lows, closes, period
          [](jsi::Runtime& rt, const jsi::Value* args, size_t count) -> jsi::Value {
            if (count < 3) {
              throw jsi::JSError(rt, "calculateCCI requires at least 3 arguments: highs, lows, closes");
            }
            
            auto highs = helpers::jsArrayToVector(rt, args[0]);
            auto lows = helpers::jsArrayToVector(rt, args[1]);
            auto closes = helpers::jsArrayToVector(rt, args[2]);
            int period = count > 3 ? static_cast<int>(args[3].asNumber()) : 20;
            
            auto result = indicators::calculateCCI(highs, lows, closes, period);
            return helpers::vectorToJSArray(rt, result);
          }
        );
      }
      
      // ========== ATR ==========
      if (propName == "calculateATR") {
        return jsi::Function::createFromHostFunction(
          runtime,
          name,
          4,  // highs, lows, closes, period
          [](jsi::Runtime& rt, const jsi::Value* args, size_t count) -> jsi::Value {
            if (count < 3) {
              throw jsi::JSError(rt, "calculateATR requires at least 3 arguments: highs, lows, closes");
            }
            
            auto highs = helpers::jsArrayToVector(rt, args[0]);
            auto lows = helpers::jsArrayToVector(rt, args[1]);
            auto closes = helpers::jsArrayToVector(rt, args[2]);
            int period = count > 3 ? static_cast<int>(args[3].asNumber()) : 14;
            
            auto result = indicators::calculateATR(highs, lows, closes, period);
            return helpers::vectorToJSArray(rt, result);
          }
        );
      }
      
      // Return undefined for unknown properties
      return jsi::Value::undefined();
    }
    
  } // namespace reactnative
} // namespace chart

