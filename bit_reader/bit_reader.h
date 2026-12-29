/*
will read the next bit and next n bits as a number
*/
#pragma once
#include <cstdint>
#include <vector>

class bit_reader {
    public:
        bit_reader(const std::vector<uint8_t>& bytes);

        uint32_t read_bits(uint32_t num_bits);

        uint8_t is_out_of_data();
        
    private:
        std::vector<uint8_t> bytes_to_read;
        uint32_t byte_index;
        uint8_t bit_offset;
        uint8_t out_of_data; //tells caller whether we ran out of data to read (1 means we did)
};