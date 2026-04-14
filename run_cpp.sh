#!/usr/bin/env bash
set -euo pipefail

BIN_DIR="/Users/passersbyc/代码/数据结构代码实践/二进制文件夹"

if [[ $# -lt 1 ]]; then
  echo "Usage: $0 /abs/path/to/file.cpp [-- program_args...]"
  exit 2
fi

SRC="$1"
shift || true

if [[ ! -f "$SRC" ]]; then
  echo "Source file not found: $SRC"
  exit 2
fi

RUN_ARGS=()
if [[ $# -gt 0 ]]; then
  if [[ "$1" == "--" ]]; then
    shift || true
  fi
  RUN_ARGS=("$@")
fi

mkdir -p "$BIN_DIR"

base="$(basename "$SRC")"
name="${base%.*}"
OUT="$BIN_DIR/$name"

CXX="${CXX:-g++}"
CXXFLAGS=(-std=c++17 -Wall -Wextra -Wpedantic -O2)
if [[ -n "${EXTRA_CXXFLAGS:-}" ]]; then
  read -r -a extra <<<"${EXTRA_CXXFLAGS}"
  CXXFLAGS+=("${extra[@]}")
fi

"$CXX" "${CXXFLAGS[@]}" "$SRC" -o "$OUT"
echo "$OUT"
if ((${#RUN_ARGS[@]})); then
  "$OUT" "${RUN_ARGS[@]}"
else
  "$OUT"
fi