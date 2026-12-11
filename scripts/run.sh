#!/usr/bin/env bash
# Build (if needed) and run the game.
set -euo pipefail
cd "$(dirname "$0")/.."

if [[ ! -x build/game_engine ]]; then
    ./scripts/build.sh
fi

exec ./build/game_engine "$@"
