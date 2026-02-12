#!/usr/bin/env bash

set -euo pipefail

cmake -B build

if [ "$#" -gt 0 ]; then
	cmake --build build --target "$@"
else
	cmake --build build
fi

cmake --install build --prefix install
