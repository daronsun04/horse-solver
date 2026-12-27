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

        void read_chunk_data(std::ifstream& file);
};

