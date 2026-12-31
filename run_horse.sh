#!/usr/bin/env bash
set -euo pipefail

mapfile -d '' cpp_files < <(find . -path './test_files' -prune -o -name '*.cpp' -print0)

g++ -std=c++20 -Wall -Wextra -g -fsanitize=address,undefined "${cpp_files[@]}" -o run_horse
mkdir -p output
rm -f output/*.ppm
./run_horse "$@"