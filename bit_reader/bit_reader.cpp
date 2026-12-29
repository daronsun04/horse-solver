#include "bit_reader.h"

bit_reader::bit_reader(const std::vector<uint8_t>& bytes) {
    bytes_to_read = bytes;
    byte_index = 0;
    bit_offset = 0;
    out_of_data = 0;
}

uint8_t bit_reader::is_out_of_data() {
    return out_of_data;
}

uint32_t bit_reader::read_bits(uint32_t num_bits) {
    uint32_t bits_read = 0; //since the num bits will never be more than 16 we should be fine here
    uint32_t i = 0;
    for(; i<num_bits && byte_index<bytes_to_read.size(); i++) {
        bits_read |= (((bytes_to_read[byte_index]) >> bit_offset) & 0x1u) << i;
        bit_offset = bit_offset + 1;
        if(bit_offset >= 8) {
            bit_offset = 0;
            byte_index = byte_index + 1;
        }
    }
    if(i < num_bits) { //if our loop ends early we know we're out of data
        out_of_data = 1;   
    }
    return bits_read;
}

