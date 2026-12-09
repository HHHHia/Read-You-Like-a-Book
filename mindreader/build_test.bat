@echo off
setlocal
set ROOT=%~dp0
rem g++ must be on PATH; otherwise set GXX to its full path before running:
rem   set GXX=C:\path\to\g++.exe
if "%GXX%"=="" set GXX=g++

"%GXX%" -std=c++20 -O2 -Wall -Wextra "%ROOT%src\core.cpp" "%ROOT%tests\test_core.cpp" -o "%ROOT%tests\test_core.exe"

if errorlevel 1 (
  echo BUILD FAILED
  pause
  exit /b 1
)

"%ROOT%tests\test_core.exe"
pause
