#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BIN_DIR="$SCRIPT_DIR/.BinaryFile"

if [[ $# -lt 1 ]]; then
  # 如果没传参数，自动寻找当前目录及子目录下最新修改的 .cpp 文件 (macOS stat 语法)
  SRC=$(find . -name "*.cpp" -type f -exec stat -f "%m %N" {} + 2>/dev/null | sort -nr | head -n 1 | cut -d' ' -f2- || true)
  if [[ -z "$SRC" ]]; then
    echo "用法: $0 <文件路径.cpp> [-- 运行参数...]"
    echo "提示: 直接运行不带参数，会自动编译执行最近修改的 .cpp 文件。"
    exit 2
  fi
  echo "[Auto-Run] 自动检测到最新修改的文件: $SRC"
else
  SRC="$1"
  shift || true
fi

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
echo "[Success] 编译成功，开始运行 $name ..."
echo "========================================"
if ((${#RUN_ARGS[@]})); then
  "$OUT" "${RUN_ARGS[@]}"
else
  "$OUT"
fi
echo "========================================"