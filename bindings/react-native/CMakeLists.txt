# ============================================================================
# 📄 bindings/react-native/CMakeLists.txt
# Build configuration for React Native JSI bindings
# ============================================================================

cmake_minimum_required(VERSION 3.16)

# Note: This is a template CMakeLists.txt
# In a real React Native project, you would integrate this with
# React Native's build system (Gradle for Android, Xcode for iOS)

# ============= REACT NATIVE JSI BINDINGS =============
# This would typically be built as part of the React Native app
# For standalone build (testing), you can use this:

if(BUILD_REACT_NATIVE_BINDINGS)
  add_library(chart_react_native STATIC
    src/ChartModule.cpp
    src/helpers.cpp
  )
  
  target_include_directories(chart_react_native PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/../../core
    # React Native JSI headers would be here
    # ${REACT_NATIVE_JSI_INCLUDE_DIR}
  )
  
  target_link_libraries(chart_react_native
    chart_core
    # React Native JSI library would be linked here
    # ${REACT_NATIVE_JSI_LIB}
  )
  
  # Set C++ standard
  set_target_properties(chart_react_native PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
  )
endif()

# ============================================================================
# Integration Notes:
# ============================================================================
# 
# For React Native integration:
# 
# 1. iOS (Xcode):
#    - Add ChartModule.cpp, helpers.cpp to Xcode project
#    - Link against chart_core static library
#    - Include React Native JSI headers from node_modules
#    - Register module in AppDelegate or similar
# 
# 2. Android (Gradle):
#    - Add CMakeLists.txt to android/app/src/main/cpp/
#    - Configure in android/app/build.gradle:
#      externalNativeBuild {
#        cmake {
#          path "src/main/cpp/CMakeLists.txt"
#        }
#      }
#    - Link against chart_core
#    - Register module in MainApplication.java
# 
# 3. JSI Module Registration:
#    - Call ChartModule::install(runtime) in native code
#    - This exposes ChartNative global object to JavaScript
# 
# ============================================================================

