//definitions for png decoder
#include "png_decoder.h"
#include <fstream>
#include <iostream>
#include <cstdint>

png_decoder::png_decoder() { //constructor

}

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
    

    
    //TODO return actual image lol
    return image{};
}