// ============================================================================
// 📄 bindings/react-native/src/ChartModule.h
// Mục đích: JSI Bridge Module Header for React Native
// ============================================================================

#ifndef CHART_MODULE_H
#define CHART_MODULE_H

#include <jsi/jsi.h>
#include <memory>

using namespace facebook;

namespace chart {
  namespace reactnative {
    
    // ========================================================================
    // ChartModule: JSI Module for React Native
    // ========================================================================
    class ChartModule : public jsi::HostObject {
    public:
      // Install the module into JSI runtime
      static void install(jsi::Runtime& runtime);
      
      // JSI HostObject methods
      jsi::Value get(jsi::Runtime& runtime, const jsi::PropNameID& name) override;
      
    private:
    };
    
  } // namespace reactnative
} // namespace chart

#endif // CHART_MODULE_H

