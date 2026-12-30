/*png decoder that will take the general formatting of a png and decode it into 
an image our program can use (defined in the image class)
*/
#pragma once
#include <string>
#include <cstdint>
#include <fstream>
#include <iostream>
#include "../image/image.h"

class png_decoder {
    public:
        png_decoder();

        image decode_png(const std::string& path); //will likely decode the png and load it in
    private:
        //helper function that converts 4 bytes to a usable number
        uint32_t four_bytes_to_num(const uint8_t four_bytes[4]);

        //helper struct to keep track of an already extracted chunk
        struct png_chunk {
            std::string name; //four character string for the name
            uint32_t length; //lengths in png files are 4 bytes
        };

        //helper function to extract useful info from png 
        //(only get the next name and next length every call)
        png_chunk get_next_chunk(std::ifstream& file);

        struct IHDR_info {
            uint32_t width;
            uint32_t height;
            uint8_t bit_depth;
            uint8_t color_type;
            //for now dont worry about the others
            uint8_t interlace; //is all the stuff stored out of order and a pain to decode
        };

        std::vector<uint8_t> reverse_row_filters(const std::vector<uint8_t>& decompressed, size_t width, size_t height, size_t bytes_per_pixel);
        
};

