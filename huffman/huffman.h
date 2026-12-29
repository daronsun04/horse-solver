/*
class to interface with the deflate compressed stream inside PNG IDAT chunks
this class only knows about huffman codes and a separate piece with hadnle deflate and use 
several of these since each block has its own set of lengths
*/
#pragma once
#include "../bit_reader/bit_reader.h"
#include <cstdint>
#include <vector>
#include <iostream>

//size 15 is an arbitrary rule in the deflate spec so our huffman codes only need to be up to 15 size
const uint8_t max_code_length = 15;

class huffman {
    public:
        huffman(const std::vector<uint16_t>& code_lengths); //takes an array of code lengths for each symbol like ex: {2 2 2 3 3} for {A B C D E}

        uint16_t decode_next_symbol(bit_reader& IDAT_reader);
    private:
    /*
        the idea feels kind of abstract but offset = code - smallest_code[len]
        if offset is less than count[len], then we know it's a valid code
        then position in the symbols = start_index[len] + offset
    */
        uint16_t count[max_code_length + 1] = {}; //keeps tracks of how many codes have a length defined by indice
        uint16_t smallest_code[max_code_length + 1] = {}; //keeps track of the smallest valid code at each length
        uint16_t start_index[max_code_length + 1] = {}; //keeps track of where the group begins in the symbol table
        std::vector<uint16_t> symbols; //a vector of all the symbols indexed by position
};