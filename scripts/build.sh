#!/usr/bin/env bash
# Build the engine (Debug by default).
set -euo pipefail
cd "$(dirname "$0")/.."

BUILD_TYPE="${1:-Debug}"

echo "==> Configuring ($BUILD_TYPE)..."
cmake -B build -DCMAKE_BUILD_TYPE="$BUILD_TYPE"

echo "==> Building..."
cmake --build build -j"$(nproc 2>/dev/null || echo 2)"

echo "==> Done. Binaries in ./build/"
ls -1 build/ | grep -E '^(game_engine|hello_window|engine_tests)$' || true
