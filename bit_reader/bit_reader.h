/*
will read the next bit and next n bits as a number
*/
#pragma once
#include <cstdint>
#include <vector>

class bit_reader {
    public:
        bit_reader(std::vector<uint8_t> bytes);

        uint32_t read_bits();
    private:
        std::vector<uint8_t> bytes_to_read;
};