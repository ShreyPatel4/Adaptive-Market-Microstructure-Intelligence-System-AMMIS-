#!/usr/bin/env bash
set -euo pipefail

BUILD_DIR=${1:-build/debug}

if [ ! -f "${BUILD_DIR}/compile_commands.json" ]; then
  echo "compile_commands.json not found in ${BUILD_DIR}. Did you run cmake --preset?" >&2
  exit 1
fi

mapfile -t SOURCES < <(find src include -type f \( -name '*.cpp' -o -name '*.hpp' \))

if [ ${#SOURCES[@]} -eq 0 ]; then
  echo "No source files found for clang-tidy" >&2
  exit 0
fi

clang-tidy --config-file=.clang-tidy --quiet "${SOURCES[@]}" -p "${BUILD_DIR}"
