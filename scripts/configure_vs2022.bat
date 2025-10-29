@echo off
setlocal
if not exist build mkdir build
cd build
cmake -G "Visual Studio 17 2022" -A x64 -DCMAKE_BUILD_TYPE=Release ..
echo.
echo Now open VocalStabilizer.sln in Visual Studio or run: cmake --build . --config Release
endlocal
