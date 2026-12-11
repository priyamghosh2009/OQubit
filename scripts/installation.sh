#!/usr/bin/env bash
cd "$(dirname "$0")/.."
set -euo pipefail
echo "================================"
echo "       Installing OQubit"
echo "================================"
PYTHON="${PYTHON:-python3}"
if ! command -v "$PYTHON" >/dev/null 2>&1; then
    echo "Error: Python not found."
    exit 1
fi
"$PYTHON" -m pip install .
echo
echo "OQubit installation completed successfully!"