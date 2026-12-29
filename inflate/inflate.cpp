#include "inflate.h"
#include "../huffman/huffman.h"
const uint8_t zlib_header_bits = 2*8;
const uint8_t bfinal_bits = 1;
const uint8_t btype_bits = 2;
const uint8_t hlit_bits = 5;
const uint8_t hdist_bits = 5;
const uint8_t hclen_bits = 4;

const uint16_t hlit_offset = 257;
const uint8_t hdist_offset = 1;
const uint8_t hclen_offset = 4;

//order comes from the RFC 1951 permuted order or something (i think is purely spec)
const uint8_t num_code_length_codes = 19; //there are always 19 code length codes
const uint8_t code_length_order[num_code_length_codes] = {16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15};
const uint8_t code_length_bits = 3; //always read 3 bits per code length

const uint16_t hlit_end_of_block = 256;

inflate::inflate(const std::vector<uint8_t>& compressed_data) 
    : inflate_bit_reader(compressed_data){
}

std::vector<uint8_t> inflate::decompress() {
    //first we read the header of the compressed data
    uint32_t zlib_header = inflate_bit_reader.read_bits(zlib_header_bits); //skip the first 2 bytes (zlib data);
    //read first bit to see whether it is the last block
    uint32_t bfinal = inflate_bit_reader.read_bits(bfinal_bits);
    uint32_t btype = inflate_bit_reader.read_bits(btype_bits);
    uint32_t hlit = hlit_offset + inflate_bit_reader.read_bits(hlit_bits);
    uint32_t hdist = hdist_offset + inflate_bit_reader.read_bits(hdist_bits);
    uint32_t hclen = hclen_offset + inflate_bit_reader.read_bits(hclen_bits);
    std::cout << "zlib: " << zlib_header << ", bfinal: " << bfinal << ", btype: " << btype << ", hlit: " << hlit << ", hdist: " << hdist << ", hclen: " << hclen << std::endl; 
    
    //after the header we read hclen# separate 3-bit numbers of bit length
    //and the symbols for these arrive in RFC 1951's permuted order
    std::vector<uint16_t> code_length_bit_lengths(num_code_length_codes, 0);
    for(uint16_t i = 0; i < hclen; i++) { //read the code length
        code_length_bit_lengths[code_length_order[i]] = inflate_bit_reader.read_bits(code_length_bits);
    }

    //print elements purely for debug //TODO: comment out when done verifying
    std::cout << "printing bit lengths (comment out when done testing lol):" << std::endl;
    for(uint16_t bit_length : code_length_bit_lengths) {
        std::cout << bit_length << " ";
    }
    std::cout << std::endl;

    //now that we have our code_lengths per symbol we can FINALLY use the huffman class
    huffman inflate_huffman = huffman(code_length_bit_lengths);
    //now we need hlit + hdist symbols
    std::vector<uint16_t> symbols;
    uint16_t curr_symbol = 0;
    uint16_t num_times_to_repeat = 0; 
    uint16_t elem_to_repeat = 0;
    while(symbols.size() < hlit+hdist) {
        curr_symbol = inflate_huffman.decode_next_symbol(inflate_bit_reader);
        if(curr_symbol == 65535) {
            std::cerr << "[ERROR] invalid huffman code symbol was read" << std::endl;
            return std::vector<uint8_t>();
        }

        if(curr_symbol <= 15) {
            //it is a lengths so add it to the list
            symbols.push_back(curr_symbol);
        } else if (curr_symbol == 16) {
            num_times_to_repeat = inflate_bit_reader.read_bits(2); //will never be out of sync with huffman cause references the same bit reader
            num_times_to_repeat += 3; //arbitrary spec again
            if(symbols.empty()) {
                std::cerr << "[ERROR] something is very wrong in inflate symbol 16" << std::endl;
                return std::vector<uint8_t>();
            }
            elem_to_repeat = symbols.back();
            for(int i = 0; i<num_times_to_repeat; i++) {
                symbols.push_back(elem_to_repeat);
            }
        } else if (curr_symbol == 17) {
            num_times_to_repeat = inflate_bit_reader.read_bits(3); //will never be out of sync with huffman cause references the same bit reader
            num_times_to_repeat += 3; //arbitrary spec again
            elem_to_repeat = 0;
            for(int i = 0; i<num_times_to_repeat; i++) {
                symbols.push_back(elem_to_repeat);
            }
        } else if (curr_symbol == 18) {
            num_times_to_repeat = inflate_bit_reader.read_bits(7); //will never be out of sync with huffman cause references the same bit reader
            num_times_to_repeat += 11; //arbitrary spec again
            elem_to_repeat = 0;
            for(int i = 0; i<num_times_to_repeat; i++) {
                symbols.push_back(elem_to_repeat);
            }
        } else {
            std::cerr << "[ERROR] something is very wrong in inflate" << std::endl;
            return std::vector<uint8_t>();
        }
    }

    //print elements purely for debug //TODO: comment out when done verifying
    std::cout << "printing symbols size and first 10 symbols (comment out when done testing lol):" << std::endl;
    std::cout << "symbol size: " << symbols.size() << " first ten: ";
    for(int i = 0; i<10; i++) {
        std::cout << symbols[i] << " ";
    }
    std::cout << std::endl;

    //now we want to actually fill our decompressed bytes and return it
    //our current symbol lengths are made of the hlit huffman chunk and the hdist huffman chunk
    //note: the reason we have to split after is because the spec allows runs to cross boundaries between the two lists
    std::vector<uint16_t> hlit_symbols(symbols.begin(), symbols.begin()+hlit);
    //we don't include the last element
    std::vector<uint16_t> hdist_symbols(symbols.begin()+hlit, symbols.begin() + hlit + hdist);
    //make huffman of the two 
    huffman hlit_huffman(hlit_symbols);
    huffman hdist_huffman(hdist_symbols);

    //stop hlit decoding when we get an endof block marker
    uint16_t curr_hlit_symb = 0;
    while(curr_hlit_symb != hlit_end_of_block) {
        curr_hlit_symb = hlit_huffman.decode_next_symbol(inflate_bit_reader);
        if(curr_hlit_symb == 65535) {
            std::cerr << "[ERROR] invalid hlit symbol" << std::endl;
            return std::vector<uint8_t>();
        }
        if(curr_hlit_symb < hlit_end_of_block) {
            //byte to write
            decompressed_bytes.push_back((uint8_t)(curr_hlit_symb));
        } else if (curr_hlit_symb > hlit_end_of_block) {
            
        }
    }

    return std::vector<uint8_t>();
}