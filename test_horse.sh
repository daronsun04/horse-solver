#!/usr/bin/env bash
set -euo pipefail #exit on error, unset variables, or failed pipeline commands

#compiles all .cpp files with C++20
g++ -std=c++20 -Wall -Wextra -g -fsanitize=address,undefined test_files/test_horse.cpp png_decoder/*.cpp bit_reader/*.cpp huffman/*.cpp inflate/*.cpp image/*.cpp grid_finder/*.cpp grid_decoder/*.cpp -o test_horse
mkdir -p test_output/tile
rm -f test_output/*.ppm test_output/tile/*.ppm
./test_horse