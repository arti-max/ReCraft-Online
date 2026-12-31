#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
BUILD_DIR="$ROOT_DIR/build-win"

if ! command -v x86_64-w64-mingw32-g++ >/dev/null 2>&1; then
    echo "Error: not found x86_64-w64-mingw32-g++" >&2
    exit 1
fi

cmake -S "$ROOT_DIR" -B "$BUILD_DIR" \
    -DCMAKE_SYSTEM_NAME=Windows \
    -DCMAKE_C_COMPILER=x86_64-w64-mingw32-gcc \
    -DCMAKE_CXX_COMPILER=x86_64-w64-mingw32-g++ \
    -DCMAKE_RC_COMPILER=x86_64-w64-mingw32-windres \
    -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_CXX_FLAGS="-static -static-libgcc -static-libstdc++" \
    -DCMAKE_EXE_LINKER_FLAGS="-static"

cmake --build "$BUILD_DIR" -j"$(nproc)"

echo "Done: $BUILD_DIR/bin/ReCraftServer.exe"