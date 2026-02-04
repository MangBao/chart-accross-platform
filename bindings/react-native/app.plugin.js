// ============================================================================
// 📄 bindings/react-native/app.plugin.js
// Expo Config Plugin for Chart Library Native Module
// ============================================================================

const { withDangerousMod, withXcodeProject, withAndroidManifest } = require('@expo/config-plugins');
const fs = require('fs');
const path = require('path');

/**
 * Expo Config Plugin để tự động setup native module
 * 
 * ⚠️ LƯU Ý: Plugin này chỉ là helper. Bạn vẫn cần manual setup:
 * - Add native files vào Xcode project (iOS)
 * - Configure CMakeLists.txt (Android)
 * - Register JSI module trong native code
 * 
 * Xem EXPO_SETUP.md để biết chi tiết.
 * 
 * Usage trong app.json/app.config.js:
 * {
 *   "expo": {
 *     "plugins": [
 *       "./node_modules/chart-library-native/app.plugin.js"
 *     ]
 *   }
 * }
 */
const withChartLibrary = (config) => {
  // iOS: Add native files to Xcode project
  config = withXcodeProject(config, (config) => {
    const xcodeProject = config.modResults;
    
    // Note: Full implementation would require:
    // 1. Add ChartModule.cpp, helpers.cpp to Xcode project
    // 2. Link chart_core static library
    // 3. Add header search paths
    // 4. Register module in AppDelegate.mm
    // 
    // For now, this is a placeholder. Manual setup is required.
    // See EXPO_SETUP.md for detailed instructions.
    
    console.log('📱 Chart Library: iOS native files need to be added manually');
    console.log('   See EXPO_SETUP.md for instructions');
    
    return config;
  });
  
  // Android: Configure CMake/Gradle
  config = withAndroidManifest(config, (config) => {
    // Note: Full implementation would require:
    // 1. Copy CMakeLists.txt to android/app/src/main/cpp/
    // 2. Configure externalNativeBuild in build.gradle
    // 3. Link chart_core library
    // 4. Register module in MainApplication.java
    //
    // For now, this is a placeholder. Manual setup is required.
    // See EXPO_SETUP.md for detailed instructions.
    
    console.log('📱 Chart Library: Android native configuration needs manual setup');
    console.log('   See EXPO_SETUP.md for instructions');
    
    return config;
  });
  
  return config;
};

module.exports = withChartLibrary;

