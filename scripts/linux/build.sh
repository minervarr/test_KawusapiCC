#!/usr/bin/env bash
# Build test_KobuzapiLib (which compiles the sibling src_KobuzapiLib) and run its tests on Linux.
# Moved here and rewritten from src_KobuzapiLib/scripts/linux: build scripts are per platform and do not belong in src_.
# Needs cmake, a C++17 compiler, system libcurl and TagLib 2 (Arch: pacman -S curl taglib; Debian: libcurl4-openssl-dev libtag1-dev).
# Not how consumers use the library: they add_subdirectory() src_KobuzapiLib themselves.
set -e

root="$(cd "$(dirname "$0")/../.." && pwd)"
build="${1:-$root/build}"

cmake -S "$root" -B "$build" -DCMAKE_BUILD_TYPE=Debug
cmake --build "$build" -j"$(nproc)"
ctest --test-dir "$build" --output-on-failure

echo
echo "Done: $build (kobuzapi_core, arc_util, arc_net, arc_tag and the tests)"
