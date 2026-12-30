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

struct code_range {
    uint16_t base;
    uint8_t extra_bits;
};

//table taken from RFC 1951 section 3.2.5 
//codes 257-285
const code_range length_table[29] = {{3, 0}, {4, 0}, {5, 0}, {6, 0}, {7, 0}, {8, 0}, {9, 0}, {10, 0}, {11, 1}, {13, 1}, {15, 1}, {17, 1}, {19, 2}, {23, 2}, {27, 2}, {31, 2}, {35, 3}, {43, 3}, {51, 3}, {59, 3}, {67, 4}, {83, 4}, {99, 4}, {115, 4}, {131, 5}, {163, 5}, {195, 5}, {227, 5}, {258, 0}};

//table taken from RFC 1951 section 3.2.5 
//codes 0-29
const code_range distance_table[30] = {{1, 0}, {2, 0}, {3, 0}, {4, 0}, {5, 1}, {7, 1}, {9, 2}, {13, 2}, {17, 3}, {25, 3}, {33, 4}, {49, 4}, {65, 5}, {97, 5}, {129, 6}, {193, 6}, {257, 7}, {385, 7}, {513, 8}, {769, 8}, {1025, 9}, {1537, 9}, {2049, 10}, {3073, 10}, {4097, 11}, {6145, 11}, {8193, 12}, {12289, 12}, {16385, 13}, {24577, 13}};

const uint16_t max_length_symbol = 285;
const uint16_t max_distance_symbol = 29;

inflate::inflate(const std::vector<uint8_t>& compressed_data) 
    : inflate_bit_reader(compressed_data){
}

std::vector<uint8_t> inflate::decompress() {
    //first we read the header of the compressed data
    // uint32_t zlib_header = inflate_bit_reader.read_bits(zlib_header_bits); //skip the first 2 bytes (zlib data);
    inflate_bit_reader.read_bits(zlib_header_bits); //unused zlib header just use to skip over

    //declare bfinal outside since it's our stopping condition
    uint32_t bfinal = 0;

    do {
        //read first bit to see whether it is the last block
        bfinal = inflate_bit_reader.read_bits(bfinal_bits);
        uint32_t btype = inflate_bit_reader.read_bits(btype_bits);
        if(btype !=2) {
            std::cerr << "[ERROR] b type of " << btype << " not yet supported" << std::endl;
            return std::vector<uint8_t>();
        }
        uint32_t hlit = hlit_offset + inflate_bit_reader.read_bits(hlit_bits);
        uint32_t hdist = hdist_offset + inflate_bit_reader.read_bits(hdist_bits);
        uint32_t hclen = hclen_offset + inflate_bit_reader.read_bits(hclen_bits);
        // std::cout << "zlib: " << zlib_header << ", bfinal: " << bfinal << ", btype: " << btype << ", hlit: " << hlit << ", hdist: " << hdist << ", hclen: " << hclen << std::endl; 
        
        //after the header we read hclen# separate 3-bit numbers of bit length
        //and the symbols for these arrive in RFC 1951's permuted order
        std::vector<uint16_t> code_length_bit_lengths(num_code_length_codes, 0);
        for(uint16_t i = 0; i < hclen; i++) { //read the code length
            code_length_bit_lengths[code_length_order[i]] = inflate_bit_reader.read_bits(code_length_bits);
        }

        // //print elements purely for debug //TODO: comment out when done verifying
        // std::cout << "printing bit lengths (comment out when done testing lol):" << std::endl;
        // for(uint16_t bit_length : code_length_bit_lengths) {
        //     std::cout << bit_length << " ";
        // }
        // std::cout << std::endl;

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

        // //print elements purely for debug //TODO: comment out when done verifying
        // std::cout << "printing symbols size and first 10 symbols (comment out when done testing lol):" << std::endl;
        // std::cout << "symbol size: " << symbols.size() << " first ten: ";
        // for(int i = 0; i<10; i++) {
        //     std::cout << symbols[i] << " ";
        // }
        // std::cout << std::endl;

        //now we want to actually fill our decompressed bytes and return it
        //our current symbol lengths are made of the hlit huffman chunk and the hdist huffman chunk
        //note: the reason we have to split after is because the spec allows runs to cross boundaries between the two lists
        std::vector<uint16_t> hlit_symbols(symbols.begin(), symbols.begin()+hlit);
        //we don't include the last element
        std::vector<uint16_t> hdist_symbols(symbols.begin()+hlit, symbols.begin() + hlit + hdist);
        //make huffman of the two 
        huffman hlit_huffman(hlit_symbols);
        huffman hdist_huffman(hdist_symbols);

        //for copy instruction
        uint32_t length = 0;
        uint32_t distance = 0;
        uint8_t byte_to_copy = 0;
        uint16_t distance_symbol;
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
                //curr_hlit_symb is the length
                //and then hdist_huffman gives the distance we copy backwards
                if(curr_hlit_symb > max_length_symbol) { //if our symbol is larger than the max it's invalid
                    std::cerr << "[ERROR] invalid length symbol: " << curr_hlit_symb << std::endl;
                    return std::vector<uint8_t>();
                }
                
                const code_range& length_info = length_table[curr_hlit_symb-hlit_offset]; //look up symbol's row in length table
                //length = base + extra bits
                length = length_info.base + inflate_bit_reader.read_bits(length_info.extra_bits); //extra bits from hlit
                
                distance_symbol = hdist_huffman.decode_next_symbol(inflate_bit_reader);
                if(distance_symbol == 65535 || distance_symbol > max_distance_symbol) {
                    std::cerr << "[ERROR] invalid distance symbol: " << distance_symbol << std::endl;
                    return std::vector<uint8_t>();
                }
                const code_range& distance_info = distance_table[distance_symbol];
                //distance follows the same base + extra bits rule
                distance = distance_info.base + inflate_bit_reader.read_bits(distance_info.extra_bits);
                if(distance == 0 || distance > decompressed_bytes.size()) {
                    std::cerr << "[ERROR] invalid distance: " << distance << std::endl;
                    return std::vector<uint8_t>();
                }

                //copy into the decompressed bytes based on the distance we need to copy and stuff
                for(uint32_t i = 0; i < length; i++) {
                    byte_to_copy = decompressed_bytes[decompressed_bytes.size() - distance];
                    decompressed_bytes.push_back(byte_to_copy);
                }
            }
        }
    } while (bfinal == 0);

    // std::cout << "printing decompressed_bytes size: " << decompressed_bytes.size() << std::endl;

    return decompressed_bytes;
}