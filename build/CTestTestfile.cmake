# CMake generated Testfile for 
# Source directory: C:/DevSpace/Research/chart-across-platform
# Build directory: C:/DevSpace/Research/chart-across-platform/build
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
if(CTEST_CONFIGURATION_TYPE MATCHES "^([Dd][Ee][Bb][Uu][Gg])$")
  add_test(IndicatorTests "C:/DevSpace/Research/chart-across-platform/build/Debug/chart_tests.exe")
  set_tests_properties(IndicatorTests PROPERTIES  _BACKTRACE_TRIPLES "C:/DevSpace/Research/chart-across-platform/CMakeLists.txt;49;add_test;C:/DevSpace/Research/chart-across-platform/CMakeLists.txt;0;")
elseif(CTEST_CONFIGURATION_TYPE MATCHES "^([Rr][Ee][Ll][Ee][Aa][Ss][Ee])$")
  add_test(IndicatorTests "C:/DevSpace/Research/chart-across-platform/build/Release/chart_tests.exe")
  set_tests_properties(IndicatorTests PROPERTIES  _BACKTRACE_TRIPLES "C:/DevSpace/Research/chart-across-platform/CMakeLists.txt;49;add_test;C:/DevSpace/Research/chart-across-platform/CMakeLists.txt;0;")
elseif(CTEST_CONFIGURATION_TYPE MATCHES "^([Mm][Ii][Nn][Ss][Ii][Zz][Ee][Rr][Ee][Ll])$")
  add_test(IndicatorTests "C:/DevSpace/Research/chart-across-platform/build/MinSizeRel/chart_tests.exe")
  set_tests_properties(IndicatorTests PROPERTIES  _BACKTRACE_TRIPLES "C:/DevSpace/Research/chart-across-platform/CMakeLists.txt;49;add_test;C:/DevSpace/Research/chart-across-platform/CMakeLists.txt;0;")
elseif(CTEST_CONFIGURATION_TYPE MATCHES "^([Rr][Ee][Ll][Ww][Ii][Tt][Hh][Dd][Ee][Bb][Ii][Nn][Ff][Oo])$")
  add_test(IndicatorTests "C:/DevSpace/Research/chart-across-platform/build/RelWithDebInfo/chart_tests.exe")
  set_tests_properties(IndicatorTests PROPERTIES  _BACKTRACE_TRIPLES "C:/DevSpace/Research/chart-across-platform/CMakeLists.txt;49;add_test;C:/DevSpace/Research/chart-across-platform/CMakeLists.txt;0;")
else()
  add_test(IndicatorTests NOT_AVAILABLE)
endif()
