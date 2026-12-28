#include "bit_reader.h"

bit_reader::bit_reader(std::vector<uint8_t> bytes) {
    bytes_to_read = bytes;
}

