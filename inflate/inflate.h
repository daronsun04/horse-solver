/*
    inflate takes our compressed vector and gives back decompressed bytes
*/
#pragma once
#include <vector>
#include <cstdint>
#include "../bit_reader/bit_reader.h"
#include <iostream>

class inflate {
    public:
        inflate(const std::vector<uint8_t>& compressed_data);
        std::vector<uint8_t> decompress(); //decompress data
    private:
        std::vector<uint8_t> decompressed_bytes;
        bit_reader inflate_bit_reader; //will read our compressed_data
};
