# test-kobuzapi-lib: tests of the kobuzapi_core library (KawusapiCC).
# The library lives in a SIBLING repository (src-kobuzapi-lib); the documentation in doc-kobuzapi-lib.
# The original repository had NO tests. These are NEW tests written for the split:
#   - the core/ sources compile and link (kobuzapi_core, plus every public header compiled on its own);
#   - unit tests of the pure logic that needs no network, no Android and no hardware
#     (request signing, performer parsing, error mapping, JSON models, .env credentials).
# NOT covered here: platform/android (JNI + Gradle need the Android SDK/NDK), live Qobuz requests.
#
# Needs: a C++17 compiler, system libcurl (CURL::libcurl) and TagLib 2 (find_package(taglib)),
# and the engine submodule populated in src-kobuzapi-lib (git submodule update --init).
#
#   cmake -S test-kobuzapi-lib -B build -G Ninja && cmake --build build && ctest --test-dir build
cmake_minimum_required(VERSION 3.22.1)
project(kawusapicc_tests LANGUAGES C CXX)

set(KAWUSAPI_SRC_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../src-kobuzapi-lib" CACHE PATH
    "Path of the KawusapiCC library repository (src-kobuzapi-lib)")
set(KAWUSAPI_DOC_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../doc-kobuzapi-lib" CACHE PATH
    "Path of the KawusapiCC documentation repository (doc-kobuzapi-lib); informational only")
get_filename_component(KAWUSAPI_SRC_DIR "${KAWUSAPI_SRC_DIR}" ABSOLUTE BASE_DIR "${CMAKE_BINARY_DIR}")
get_filename_component(KAWUSAPI_DOC_DIR "${KAWUSAPI_DOC_DIR}" ABSOLUTE BASE_DIR "${CMAKE_BINARY_DIR}")

if(NOT EXISTS "${KAWUSAPI_SRC_DIR}/core/CMakeLists.txt")
  message(FATAL_ERROR
    "test-kobuzapi-lib: the library (src-kobuzapi-lib) was not found at '${KAWUSAPI_SRC_DIR}'.\n"
    "Clone/place src-kobuzapi-lib next to test-kobuzapi-lib, or pass -DKAWUSAPI_SRC_DIR=/path/to/src-kobuzapi-lib.")
endif()
if(NOT EXISTS "${KAWUSAPI_SRC_DIR}/engine/archive_engine/core/CMakeLists.txt")
  message(FATAL_ERROR
    "test-kobuzapi-lib: the engine submodule is empty at '${KAWUSAPI_SRC_DIR}/engine/archive_engine'.\n"
    "Run: git -C ${KAWUSAPI_SRC_DIR} submodule update --init")
endif()
if(NOT EXISTS "${KAWUSAPI_DOC_DIR}/README.md")
  message(STATUS "test-kobuzapi-lib: doc-kobuzapi-lib not found at '${KAWUSAPI_DOC_DIR}' (no test needs it).")
endif()

# The tests rely on assert()-style checks of their own (tests/check.hh) but default to Debug like the other splits.
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Debug CACHE STRING "" FORCE)
endif()
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# core/ expects the consumer to provide CURL::libcurl and a `tag` target (see src-kobuzapi-lib/core/CMakeLists.txt).
# Here: the system libcurl and the system TagLib (its imported target TagLib::tag is wrapped as `tag`).
find_package(CURL REQUIRED)
find_package(taglib CONFIG REQUIRED)
if(NOT TARGET tag)
  add_library(tag INTERFACE)
  target_link_libraries(tag INTERFACE TagLib::tag)
endif()

add_subdirectory("${KAWUSAPI_SRC_DIR}/core" "${CMAKE_CURRENT_BINARY_DIR}/core")

# Every public header must compile on its own (one translation unit per header).
set(KC_HEADERS
  api/requests.hh api/service.hh core/credentials.hh core/errors.hh core/json.hh core/models.hh
  core/signing.hh download/download.hh metadata/config.hh metadata/embedder.hh metadata/extractor.hh
  metadata/performers.hh)
set(KC_HDR_SRCS "")
foreach(h ${KC_HEADERS})
  string(REPLACE "/" "_" stem "${h}")
  set(f "${CMAKE_CURRENT_BINARY_DIR}/hdr/${stem}.cc")
  file(GENERATE OUTPUT "${f}" CONTENT "#include \"${h}\"\nint main() { return 0; }\n")
  list(APPEND KC_HDR_SRCS "${f}")
endforeach()
add_library(kc_headers_check OBJECT ${KC_HDR_SRCS})
target_link_libraries(kc_headers_check PRIVATE kobuzapi_core)
# each generated file defines main(): they are compiled, never linked together.

enable_testing()

# 1. The library itself compiles and links (cmake --build of the target; nothing is written into src_).
add_test(NAME kobuzapi_core_build
         COMMAND ${CMAKE_COMMAND} --build ${CMAKE_BINARY_DIR} --target kobuzapi_core)
add_test(NAME kobuzapi_headers_selfcontained
         COMMAND ${CMAKE_COMMAND} --build ${CMAKE_BINARY_DIR} --target kc_headers_check)

# 2. Unit tests of the pure logic.
foreach(t signing performers errors_config json env)
  add_executable(kc_${t}_test tests/${t}_test.cc)
  target_link_libraries(kc_${t}_test PRIVATE kobuzapi_core)
  target_include_directories(kc_${t}_test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/tests)
endforeach()
add_test(NAME kc_signing_test      COMMAND kc_signing_test)
add_test(NAME kc_performers_test   COMMAND kc_performers_test)
add_test(NAME kc_errors_config_test COMMAND kc_errors_config_test)
add_test(NAME kc_json_test         COMMAND kc_json_test)
add_test(NAME kc_env_test          COMMAND kc_env_test "${CMAKE_CURRENT_BINARY_DIR}/env_work")
