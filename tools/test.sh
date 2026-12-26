#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
mkdir -p build
for t in scenarios host residents chat; do
    "${CXX:-g++}" -std=c++17 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all "tests/$t.cpp" -o "build/$t"
    "build/$t"
done
