#include "../png_decoder/png_decoder.h"
#include "../bit_reader/bit_reader.h"
#include "../huffman/huffman.h"
#include "../inflate/inflate.h"

void test_read_png() {
    png_decoder myFirstDecoder;
    myFirstDecoder.decode_png("test_files/puzzle.png"); //should print nothing
    myFirstDecoder.decode_png("test_files/puzzle2.png"); //should print nothing
    myFirstDecoder.decode_png("test_files/tiny.txt"); //should be too small
    myFirstDecoder.decode_png("test_horse.sh"); //should not be valid png
    myFirstDecoder.decode_png("test_files/cut.png");
}

bool test_bit_reader() {
    std::vector<uint8_t> test_bytes = {0xec, 0xdd};
    bit_reader myFirstBitReader(test_bytes);
    uint32_t myFirstVal = myFirstBitReader.read_bits(6);
    uint32_t mySecondVal = myFirstBitReader.read_bits(4);
    if(myFirstVal != 44) {
        return 0;
    }
    if(mySecondVal != 7) {
        return 0;
    }

    std::vector<uint8_t> more_test_bytes = {0xec};
    bit_reader mySecondBitReader(more_test_bytes);
    uint32_t myThirdValue = mySecondBitReader.read_bits(8);
    if(mySecondBitReader.is_out_of_data() || myThirdValue != 236) {
        return 0;
    }

    return 1;
}

bool test_huffman() {
    huffman table({2, 2, 2, 3, 3});
    bit_reader reader({0x2e});
    uint16_t sym1 = table.decode_next_symbol(reader);
    uint16_t sym2 = table.decode_next_symbol(reader);
    uint16_t sym3 = table.decode_next_symbol(reader);

    if(sym1!= 1) {
        std::cerr << "[FAIL] first symbol: got " << sym1 << ", expected 1" << std::endl;
        return 0;
    }
    if(sym2!=3) {
        std::cerr << "[FAIL] second symbol: got " << sym2 << ", expected 3" << std::endl;
        return 0;
    }
    if(sym3!= 2) {
        std::cerr << "[FAIL] third symbol: got " << sym3 << ", expected 2" << std::endl;
        return 0;
    }
    return 1;
}

void test_inflate_fails_cleanly() {
    inflate myFirstInflater = inflate({0x78, 0x5e, 0xec, 0xdd, 0x79, 0x7c, 0x54, 0xd5, 0xfd, 0xff, 0xf1});
    myFirstInflater.decompress();
}

int main() {
    if (!test_bit_reader()) {
        std::cerr << "[FAIL] test_bit_reader failed" << std::endl;
        return 1;
    }
    if (!test_huffman()) {
        std::cerr << "[FAIL] test_huffman failed" << std::endl;
        return 1;
    }
    std::cout << "[PASS] test horse pass self checking tests\n" << std::endl;

    std::cout << "running manual tests...\n" << std::endl;
    std::cout << "\nrunning test read png: " << std::endl;
    test_read_png();
    std::cout << "\nrunning test inflate fails cleanly: " << std::endl;
    test_inflate_fails_cleanly();

    return 0;
}