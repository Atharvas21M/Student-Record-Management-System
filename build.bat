@echo off
echo Building Student Record Management System WebAssembly binary...

where emcc >nul 2>nul
if %ERRORLEVEL% neq 0 (
    echo Error: emcc was not found in PATH.
    echo Please run emsdk_env.bat from your Emscripten installation first.
    exit /b 1
)

emcc student.c -O2 -o student.js ^
  -s EXPORTED_RUNTIME_METHODS="['cwrap','ccall','UTF8ToString','stringToUTF8']" ^
  -s EXPORTED_FUNCTIONS="['_malloc','_free']" ^
  -s MODULARIZE=0

if %ERRORLEVEL% equ 0 (
    echo Build successful: student.js and student.wasm generated.
) else (
    echo Build failed.
)

