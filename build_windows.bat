@echo off
REM Builds BeachResort.exe with MinGW-w64 (g++ must be on PATH, freeglut installed).
REM MSYS2 users: pacman -S mingw-w64-x86_64-freeglut
g++ -std=c++11 -O2 -Wall -Iinclude -Icompatibility src\*.cpp src\member1\*.cpp src\member2\*.cpp src\member3\*.cpp src\member4\*.cpp -o BeachResort.exe -lfreeglut -lopengl32 -lglu32
if errorlevel 1 (echo BUILD FAILED & pause & exit /b 1)
echo Build OK - starting...
BeachResort.exe
