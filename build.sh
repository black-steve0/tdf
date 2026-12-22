#!/usr/bin/env sh
set -e
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build -j