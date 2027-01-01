#include "../png_decoder/png_decoder.h"
#include "../bit_reader/bit_reader.h"
#include "../huffman/huffman.h"
#include "../inflate/inflate.h"
#include "../grid_finder/grid_finder.h"
#include "../grid_decoder/grid_decoder.h"
#include <iostream>
#include <string>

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

void test_display_images() {
    png_decoder myFirstDecoder;

    //case color type = 6, bit depth 8
    image myFirstImage = myFirstDecoder.decode_png("test_files/puzzle.png");
    image mySecondImage = myFirstDecoder.decode_png("test_files/puzzle2.png");
    myFirstImage.display_image_ppm("test_output/blocks");
    mySecondImage.display_image_ppm("test_output/bear");

    //case color type = 2, bit depth 8
    image myThirdImage = myFirstDecoder.decode_png("test_files/puzzle_rgb.png");
    myThirdImage.display_image_ppm("test_output/block_rgb");
}

bool test_get_pixel() {
    png_decoder myFirstDecoder;

    image myFirstImage = myFirstDecoder.decode_png("test_files/puzzle2.png");
    pixel myFirstPixel = myFirstImage.get_pixel(112, 210);
    if(myFirstPixel.R != 61 || myFirstPixel.G != 129 || myFirstPixel.B != 87) {
        return 0;
    }

    return 1;
}

bool test_set_pixel() {
    png_decoder myFirstDecoder;

    image myFirstImage = myFirstDecoder.decode_png("test_files/puzzle2.png");
    myFirstImage.set_pixel(112, 210, 255, 0, 0);
    pixel myFirstPixel = myFirstImage.get_pixel(112, 210);
    myFirstImage.display_image_ppm("test_output/altered_set_pixel");
    if(myFirstPixel.R == 255 && myFirstPixel.G == 0 && myFirstPixel.B == 0) {
        return 1;
    }
    return 0;
}

void test_get_tile() {
    png_decoder myFirstDecoder;
    image myFirstImage = myFirstDecoder.decode_png("test_files/day365_six_seven.png");

    grid_finder myFirstGridFinder(myFirstImage);
    
    grid_decoder myFirstGridDecoder(myFirstImage , myFirstGridFinder.get_grid());
    image plain_grass = myFirstGridDecoder.get_tile(0, 0);
    plain_grass.display_image_ppm("test_output/tile/grass");
    image honse = myFirstGridDecoder.get_tile(6, 6);
    honse.display_image_ppm("test_output/tile/honse");
    image unicorn = myFirstGridDecoder.get_tile(8, 3);
    unicorn.display_image_ppm("test_output/tile/unicorn");
    image portal = myFirstGridDecoder.get_tile(4, 8);
    portal.display_image_ppm("test_output/tile/portal");
    image water = myFirstGridDecoder.get_tile(3, 3);
    water.display_image_ppm("test_output/tile/water");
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
    if (!test_get_pixel()) {
        std::cerr << "[FAIL] test_get_pixel failed" << std::endl;
        return 1;
    }if (!test_set_pixel()) {
        std::cerr << "[FAIL] test_set_pixel failed" << std::endl;
        return 1;
    }
    std::cout << "[PASS] test horse pass self checking tests\n" << std::endl;

    std::cout << "running manual tests...\n" << std::endl;
    std::cout << "\nrunning test read png: " << std::endl;
    test_read_png();
    std::cout << "\nrunning test inflate fails cleanly: " << std::endl;
    test_inflate_fails_cleanly();

    std::cout << "\nrunning test display images: " << std::endl;
    test_display_images();

    std::cout << "\nrunning test get tiles: " << std::endl;
    test_get_tile();

    return 0;
}