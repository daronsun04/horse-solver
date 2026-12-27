//definitions for png decoder
#include "png_decoder.h"
#include <fstream>
#include <iostream>

png_decoder::png_decoder() { //constructor

}

//converts four bytes to a usable number (will likely convert lengths for me)
uint32_t png_decoder::four_bytes_to_num(const uint8_t four_bytes[4]) {
    return ((((uint32_t)four_bytes[0])<<8*3) | (((uint32_t)four_bytes[1])<<8*2) | (((uint32_t)four_bytes[2])<<8) | ((uint32_t)four_bytes[3]));
}

png_decoder::png_chunk png_decoder::get_next_name_length() {
    return png_chunk{"", 0};
}

//first we open the file and verify that it's a valid png we can read
//then we decode some useful info from it
image png_decoder::decode_png(const std::string& path) {
    std::ifstream file(path, std::ios::binary);

    if(!file) {
        std::cerr << "[ERROR] could not open file" << std::endl;
        return image{};
    }

    const int sig_len = 8; //png signatures are 8 bytes

    uint8_t file_signature[sig_len]; //will read the file to confirm whether it's a png
    //read first 8 bytes from file
    file.read((char *)file_signature, sig_len);

    if(!file) {
        std::cerr << "[ERROR] could not read full file signature" << std::endl;
        return image{};
    }

    //PNGs should always read 89 50 4e 47 0d 0a 1a 0a in hex => (?? P N G ?? ?? ?? ??)
    uint8_t png_signature[sig_len] = {0x89, 0x50, 0x4e, 0x47, 0x0d, 0x0a, 0x1a, 0x0a};

    for(int i = 0; i < sig_len; i++) { //confirm that is png
        if(file_signature[i] != png_signature[i]) {
            std::cerr << "[ERROR] file selected is not PNG" << std::endl;
            return image{};
        }
    }

    //helper function to read the names and get data length
    

    //TODO return actual image lol
    return image{};
}