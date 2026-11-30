#!/bin/sh
# compiles to /testing/
set -eu

DIR=$(cd "$(dirname "$0")" && pwd)
OUT_DIR="$DIR/testing"
OUT_BIN="$OUT_DIR/engine"

mkdir -p "$OUT_DIR"

clang -std=c11 -O2 -Wall -Wextra -Wpedantic \
    -o "$OUT_BIN" \
    "$DIR"/*.c

echo "built $OUT_BIN"
