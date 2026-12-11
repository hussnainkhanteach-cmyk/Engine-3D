#!/usr/bin/env bash
# Run unit tests via CTest.
set -euo pipefail
cd "$(dirname "$0")/.."

if [[ ! -x build/engine_tests ]]; then
    ./scripts/build.sh
fi

ctest --test-dir build --output-on-failure
