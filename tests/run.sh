#!/bin/sh
set -eu

DIR=$(cd "$(dirname "$0")/.." && pwd)
OUT_DIR="$DIR/testing"
OUT_BIN="$OUT_DIR/test_movegen"

mkdir -p "$OUT_DIR"
cc -std=c11 -O2 -Wall -Wextra -Wpedantic \
  -I"$DIR" \
  -o "$OUT_BIN" \
  "$DIR/movegen.c" "$DIR/attacks.c" "$DIR/tests/test_movegen.c"

"$OUT_BIN"