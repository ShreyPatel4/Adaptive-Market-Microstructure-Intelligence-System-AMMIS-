#!/usr/bin/env bash
set -euo pipefail

BUILD_DIR=${1:-build/debug}

if [ ! -f "${BUILD_DIR}/compile_commands.json" ]; then
  echo "compile_commands.json not found in ${BUILD_DIR}. Did you run cmake --preset?" >&2
  exit 1
fi

cppcheck --project="${BUILD_DIR}/compile_commands.json" --enable=warning,style,performance --inline-suppr \
  --suppress=missingIncludeSystem
