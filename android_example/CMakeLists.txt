cmake_minimum_required(VERSION 3.22.1)
project(kobuzapi_android LANGUAGES C CXX)

# src_KobuzapiLib is a sibling repository of test_KobuzapiLib (in your own app: the submodule folder).
set(KOBUZAPI_SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../../src_KobuzapiLib)

add_subdirectory(${KOBUZAPI_SRC_DIR} ${CMAKE_CURRENT_BINARY_DIR}/kobuzapi_core)

find_library(log-lib log)

add_library(kobuzapi SHARED kobuzapi_jni.cpp)

# Release-only optimizations matching the engine: thin LTO, hidden symbols,
# dead-code stripping.
target_compile_options(kobuzapi PRIVATE
    $<$<CONFIG:Release>:-O3 -flto=thin -fvisibility=hidden -fvisibility-inlines-hidden -ffunction-sections -fdata-sections -fomit-frame-pointer>
)
target_link_options(kobuzapi PRIVATE
    $<$<CONFIG:Release>:-flto=thin -Wl,--gc-sections -Wl,--exclude-libs,ALL -Wl,--strip-all>
)

target_link_libraries(kobuzapi kobuzapi_core ${log-lib})
