#include "../png_decoder/png_decoder.h"
bool test_read_png() {
    png_decoder myFirstDecoder;
    myFirstDecoder.decode_png("test_files/puzzle.png"); //should print nothing
    myFirstDecoder.decode_png("test_files/puzzle2.png"); //should print nothing
    myFirstDecoder.decode_png("test_files/tiny.txt"); //should be too small
    myFirstDecoder.decode_png("test_horse.sh"); //should not be valid png
    myFirstDecoder.decode_png("test_files/cut.png");
    return 1; //TODO make these tests self checking
}

int main() {
    if (!test_read_png()) {
        return 1;
    }
    return 0;
}