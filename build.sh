#!/usr/bin/env bash
set -e

echo "Building Student Record Management System WebAssembly binary..."

if ! command -v emcc &> /dev/null; then
    echo "Error: emcc was not found in PATH."
    echo "Please source emsdk_env.sh from your Emscripten installation first."
    exit 1
fi

emcc student.c -O2 -o student.js \
  -s EXPORTED_RUNTIME_METHODS="['cwrap','ccall','UTF8ToString','stringToUTF8']" \
  -s EXPORTED_FUNCTIONS="['_malloc','_free']" \
  -s MODULARIZE=0

echo "Build successful: student.js and student.wasm generated."

