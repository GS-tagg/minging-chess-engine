#!/bin/sh
# compiles to ./testing/
set -eu

CC=${CC:-cc}
DIR=$(cd "$(dirname "$0")" && pwd)
OUT_DIR="$DIR/testing"
OUT_BIN="$OUT_DIR/engine"

mkdir -p "$OUT_DIR"

set -- "$DIR"/*.c
START_NS=$(date +%s%N)
"$CC" -std=c11 -O3 -flto -march=native -Wall -Wextra -Wpedantic \
    -o "$OUT_BIN" "$@"
END_NS=$(date +%s%N)
ELAPSED_NS=$((END_NS - START_NS))

printf 'built: %s\n' "$OUT_BIN"
printf 'compile time: %d.%03ds\n' \
    "$((ELAPSED_NS / 1000000000))" "$(((ELAPSED_NS / 1000000) % 1000))"
printf 'binary size: %s\n' "$(du -h "$OUT_BIN" | cut -f1)"
