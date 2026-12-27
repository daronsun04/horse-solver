//definitions for png decoder
#include "png_decoder.h"

png_decoder::png_decoder() { //constructor

}

//converts four bytes to a usable number (will likely convert lengths for me)
uint32_t png_decoder::four_bytes_to_num(const uint8_t four_bytes[4]) {
    return ((((uint32_t)four_bytes[0])<<8*3) | (((uint32_t)four_bytes[1])<<8*2) | (((uint32_t)four_bytes[2])<<8) | ((uint32_t)four_bytes[3]));
}

//helper to get the name and length from chunk
//NOTE: we leave actually gathering the data for the rest of the decode_png func
png_decoder::png_chunk png_decoder::get_next_chunk(std::ifstream& file) {
    if(!file) {
        std::cerr << "[ERROR] could not get chunk from invalid file" << std::endl;
        return png_chunk{"", 0};
    }

    uint8_t length_bytes[4];
    file.read((char*)length_bytes, sizeof(length_bytes)/sizeof(length_bytes[0]));
    if(!file) {
        std::cerr << "[ERROR] could not get length from file chunk" << std::endl;
        return png_chunk{"", 0};
    }

    char name_bytes[4];
    file.read((char*)name_bytes, sizeof(name_bytes)/sizeof(name_bytes[0]));
    if(!file) {
        std::cerr << "[ERROR] could not get name from file chunk" << std::endl;
        return png_chunk{"", 0};
    }

    return png_chunk{std::string(name_bytes, 4), four_bytes_to_num(length_bytes)};
}

//first we open the file and verify that it's a valid png we can read
//then we decode some useful info from it
//check PNG signature -> check IHDR chunk -> 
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

    //get name and length from image //TODO later also put data into actual image
    std::string png_info = "";
    png_chunk curr_chunk = {"", 0};

    //IHDR should always appear first once in a png file
    // uint8_t IHDR_arr[13]; //IHDR should always be 13 bytes in a png otherwise corrupted
    curr_chunk = get_next_chunk(file);
    if(!file || curr_chunk.name.empty()) {
        //error statement already printed in get_next_chunk call
        return image{};
    }
    png_info += (curr_chunk.name + " " + std::to_string(curr_chunk.length) + "\n");
    if(curr_chunk.name != "IHDR") {
        std::cerr << "[ERROR] IHDR chunk expected but " << curr_chunk.name << " found instead." << std::endl;
        return image{};
    }
    if(curr_chunk.length != 13) {
        std::cerr << "[ERROR] IHDR chunk length is not 13 " << std::endl;
        return image{};
    }
    file.seekg((std::streamoff)curr_chunk.length, std::ios::cur); //TODO: change to reading and processing data
    if(!file) {
        std::cerr << "[ERROR] skipping chunk data failed at " << curr_chunk.name << std::endl;
        return image{};
    }
    file.seekg(4, std::ios::cur);
    if(!file) {
        std::cerr << "[ERROR] skipping chunk crc failed at " << curr_chunk.name << std::endl;
        return image{};
    }

    //TODO ring buffer to actually read data and put it somewhere
    while(curr_chunk.name != "IEND") {
        curr_chunk = get_next_chunk(file); //get name and length
        if(!file || curr_chunk.name.empty()) {
            //error statement already printed in get_next_chunk call
            return image{};
        }
        png_info += (curr_chunk.name + " " + std::to_string(curr_chunk.length) + "\n");
        
        // file.read(nullptr, curr_chunk.length); //TODO replace from nullptr with ring buf later
        file.seekg((std::streamoff)curr_chunk.length, std::ios::cur);
        if(!file) {
            std::cerr << "[ERROR] skipping chunk data failed at " << curr_chunk.name << std::endl;
            return image{};
        }
        file.seekg(4, std::ios::cur);
        if(!file) {
            std::cerr << "[ERROR] skipping chunk crc failed at " << curr_chunk.name << std::endl;
            return image{};
        }
    }
    std::cout << png_info << std::endl; //just prints png info for debugging



    //TODO return actual image lol
    return image{};
}