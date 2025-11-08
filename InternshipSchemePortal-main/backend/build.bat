@echo off
set CMAKE="C:\Program Files\CMake\bin\cmake.exe"
set MAKE=C:\msys64\mingw64\bin\mingw32-make.exe

echo Cleaning build directory...
if exist build rmdir /s /q build
mkdir build
cd build

echo Configuring...
%CMAKE% .. -G "MinGW Makefiles" -DCMAKE_MAKE_PROGRAM=%MAKE%

echo Building...
%CMAKE% --build .

echo Done.
