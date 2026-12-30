//definitions for png decoder
#include "png_decoder.h"
#include "../inflate/inflate.h"

png_decoder::png_decoder() { //constructor

}

//converts four bytes to a usable number (will likely convert lengths for me)
uint32_t png_decoder::four_bytes_to_num(const uint8_t four_bytes[4]) {
    return ((((uint32_t)four_bytes[0])<<8*3) | (((uint32_t)four_bytes[1])<<8*2) | (((uint32_t)four_bytes[2])<<8) | ((uint32_t)four_bytes[3]));
}

//paeth predictor referenced from from https://www.w3.org/TR/png-3/#9Filters
uint8_t paeth_predictor(int a, int b, int c) {
    int p = a + b - c;
    int pa = abs(p - a);
    int pb = abs(p - b);
    int pc = abs(p - c);
    if(pa <= pb && pa <= pc) {
        return (uint8_t)a;
    } else if (pb <= pc) {
        return (uint8_t)b;
    } 
    return (uint8_t)c;
}

std::vector<uint8_t> reverse_row_filters(const std::vector<uint8_t>& decompressed, size_t width, size_t height, size_t bytes_per_pixel) {
    if(bytes_per_pixel == 0) {
        std::cerr << "[ERROR] bytes per pixel must be non zero" << std::endl;
        return std::vector<uint8_t>();
    }
    //how long is the stored row?
    const size_t row_bytes = width * bytes_per_pixel;
    
    //TODO there's another thing in the stored row length

    //check decompressed.size() is what we expect

    //make the output vector, already full size

    //for each row r
        //read this row's filter byte

        //for each color byte i in the row
            //get the stored value from decompressed

            //find a (0 if this is the first pixel)
            //find b (0 if this is the first row)

            //add the right one, depending on the filter
            //save it in the output
    
    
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
//check PNG signature -> check IHDR chunk -> get compressed idat -> deflate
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
    uint8_t IHDR_arr[13]; //IHDR should always be 13 bytes in a png otherwise corrupted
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
    file.read((char*)IHDR_arr, 13); //IHDR always 13
    if(!file) {
        std::cerr << "[ERROR] reading IHDR data failed at " << curr_chunk.name << std::endl;
        return image{};
    }
    file.seekg(4, std::ios::cur);
    if(!file) {
        std::cerr << "[ERROR] skipping IHDR crc failed at " << curr_chunk.name << std::endl;
        return image{};
    }

    IHDR_info ihdr_inf; //store the ihdr info together
    ihdr_inf.width = four_bytes_to_num(IHDR_arr);
    ihdr_inf.height = four_bytes_to_num(IHDR_arr+4);
    ihdr_inf.bit_depth = IHDR_arr[8];
    ihdr_inf.color_type = IHDR_arr[9];
    ihdr_inf.interlace = IHDR_arr[12];
    if(ihdr_inf.interlace) {
        std::cerr << "[ERROR] interlace detected, not yet supported" << std::endl;
        return image{};
    }
    std::cout << "IHDRdata: width: " << ihdr_inf.width << " height: " << ihdr_inf.height << " bit_depth: " << (int)(ihdr_inf.bit_depth) << " color_type: " << (int)(ihdr_inf.color_type) << std::endl;

    uint8_t num_pixel_channels = 0; //number of channels for pixel data
    switch (ihdr_inf.color_type) { //check color type byte
        case 0:
            std::cerr << "[ERROR] color type not yet supported" << std::endl;
            return image{};
        case 2:
            std::cerr << "[ERROR] color type not yet supported" << std::endl;
            return image{};
        case 3:
            std::cerr << "[ERROR] color type not yet supported" << std::endl;
            return image{};
        case 4:
            std::cerr << "[ERROR] color type not yet supported" << std::endl;
            return image{};
        case 6:
            if(ihdr_inf.bit_depth != 8) {
                std::cerr << "[ERROR] bit depths other than 8 not yet supported for color type " << (int)(ihdr_inf.color_type) << std::endl;
                return image{};
            }
            num_pixel_channels = 4; //four for R G B followed by an alpha sample
            break;
        default:
            std::cerr << "[ERROR] invalid color type" << std::endl;
            return image{};
    }

    std::vector<uint8_t> compressed_IDAT; //vector to store all our IDAT data in one place
    int prev_IDAT_vec_size = 0;
    while(curr_chunk.name != "IEND") {
        curr_chunk = get_next_chunk(file); //get name and length
        if(!file || curr_chunk.name.empty()) {
            //error statement already printed in get_next_chunk call
            return image{};
        }
        png_info += (curr_chunk.name + " " + std::to_string(curr_chunk.length) + "\n");
        
        if(curr_chunk.name == "IDAT") {
            prev_IDAT_vec_size = compressed_IDAT.size();
            compressed_IDAT.resize(prev_IDAT_vec_size + curr_chunk.length);
            file.read((char*)compressed_IDAT.data() + prev_IDAT_vec_size, curr_chunk.length);
            if(!file) {
                std::cerr << "[ERROR] reading IDAT chunk data failed at " << curr_chunk.name << std::endl;
                return image{};
            }
            std::cout << "new IDAT size: " << compressed_IDAT.size() << std::endl;
        } else {
            file.seekg((std::streamoff)curr_chunk.length, std::ios::cur);
            if(!file) {
                std::cerr << "[ERROR] skipping chunk data failed at " << curr_chunk.name << std::endl;
                return image{};
            }
        }
        file.seekg(4, std::ios::cur);
        if(!file) {
            std::cerr << "[ERROR] skipping chunk crc failed at " << curr_chunk.name << std::endl;
            return image{};
        }
    }
    std::cout << "\n^png chunk info: " << png_info << std::endl; //just prints png info for debugging

    //inflate compressed data?
    inflate png_inflate = inflate(compressed_IDAT);
    png_inflate.decompress();
    
    //now need to undo the row filters?
    

    //TODO return actual image lol
    return image{};
}