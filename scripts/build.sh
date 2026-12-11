#!/usr/bin/env bash
cd "$(dirname "$0")/.."
set -euo pipefail
echo "================================"
echo "       Building OQubit"
echo "================================"
make clean
make build
make python
echo
echo "OQubit successfully built and installed!"