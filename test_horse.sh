#!/usr/bin/env bash
set -euo pipefail #exit on error, unset variables, or failed pipeline commands

#compiles all .cpp files with C++20
g++ -std=c++20 -Wall -Wextra -g -fsanitize=address,undefined test_files/test_read_png.cpp png_decoder/*.cpp -o test_read_png
./test_read_png