@echo off
REM Build test_KobuzapiLib (which compiles the sibling src_KobuzapiLib) and run its tests on Windows.
REM Moved here and rewritten from src_KobuzapiLib\scripts\windows. Needs CMake, Ninja, MSVC and a curl and a TagLib
REM providing CURL::libcurl / TagLib::tag CMake targets (for example through vcpkg).
setlocal
cd /d "%~dp0..\.."
set BUILD=%~1
if "%BUILD%"=="" set BUILD=build

cmake -S . -B "%BUILD%" -G Ninja -DCMAKE_BUILD_TYPE=Debug
if errorlevel 1 exit /b 1
cmake --build "%BUILD%"
if errorlevel 1 exit /b 1
ctest --test-dir "%BUILD%" --output-on-failure

echo.
echo Done: %BUILD% (kobuzapi_core, arc_util, arc_net, arc_tag and the tests)
endlocal
