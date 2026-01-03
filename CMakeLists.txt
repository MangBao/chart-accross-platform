# ============================================================================
# 📄 CMakeLists.txt
# Master build configuration for Chart Library
# ============================================================================

cmake_minimum_required(VERSION 3.16)
project(ChartLibrary)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ============= CORE LIBRARY =============
add_library(chart_core STATIC
    # Core indicators
    core/indicators/ma.cpp
    core/indicators/macd.cpp
    core/indicators/rsi.cpp
    core/indicators/kdj.cpp
    core/indicators/bollinger.cpp
    core/indicators/dmi.cpp
    core/indicators/obv.cpp
    core/indicators/cci.cpp
    core/indicators/atr.cpp
    core/indicators/williamsr.cpp
    core/indicators/roc.cpp
    core/indicators/mfi.cpp
    core/indicators/sar.cpp
    core/indicators/ichimoku.cpp
    core/indicators/stochastic.cpp
    core/indicators/momentum.cpp
    core/indicators/volume_ma.cpp
    core/indicators/adx.cpp
    
    # Math utilities (placeholder for future)
    # core/math/statistics.cpp
    # core/math/interpolation.cpp
)

# Include directories
target_include_directories(chart_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

# ============= TESTS =============
enable_testing()

add_executable(chart_tests
    tests/indicators_test.cpp
)

target_link_libraries(chart_tests chart_core)

add_test(NAME IndicatorTests COMMAND chart_tests)

# ============= C API LIBRARY =============
add_library(chart_c_api STATIC
  core/c_api/chart_api.cpp
)

target_link_libraries(chart_c_api PUBLIC chart_core)

target_include_directories(chart_c_api PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}
)

# ============= REACT NATIVE JSI BINDINGS =============
# Note: This requires React Native JSI headers to be available
# In a real React Native project, these would be provided by the RN build system
# if(REACT_NATIVE)
#   add_library(chart_jsi SHARED
#     bindings/react-native/src/jsi_bindings.cpp
#   )
#   
#   target_link_libraries(chart_jsi PUBLIC
#     chart_c_api
#   )
#   
#   target_include_directories(chart_jsi PUBLIC
#     ${CMAKE_CURRENT_SOURCE_DIR}
#     # React Native JSI headers would be here
#     # ${REACT_NATIVE_JSI_INCLUDE_DIR}
#   )
# endif()

# ============= OTHER BINDINGS (Placeholder for future) =============
# if(ANDROID)
#     add_library(chart_jni SHARED bindings/android/jni_bindings.cpp)
#     target_link_libraries(chart_jni chart_c_api)
# endif()

# if(IOS)
#     add_library(chart_ios STATIC bindings/ios/ObjC_bindings.mm)
#     target_link_libraries(chart_ios chart_c_api)
# endif()

# Build commands:
# mkdir build
# cd build
# cmake ..
# cmake --build . --config Release

