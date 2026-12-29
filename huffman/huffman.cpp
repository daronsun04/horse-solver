#include "huffman.h"

huffman::huffman(const std::vector<uint16_t>& code_lengths) {
    uint32_t symbol_vec_size = 0;
    for(uint16_t i = 0; i<code_lengths.size(); i++) {
        uint16_t len = code_lengths[i];
        if(len > 0 && len <= max_code_length) {
            count[len] += 1;
            symbol_vec_size += 1;
        }
    }
    
    //since codes are always handed out in order
    //we can run a single loop over lengths
    //every time we reach a new length add the prev count and shift left
    //lowkey just math to skip over the codes in between
    uint16_t code = 0;
    uint16_t index = 0;
    for(int len = 1; len<= max_code_length; len++) {
        code = (code + count[len-1]) << 1;
        index += count[len-1];
        if(count[len] > 0) {
            smallest_code[len] = code;
            start_index[len] = index;
        }
    }
    
    //fill symbol vector
    std::vector<uint16_t> placed(max_code_length + 1, 0);
    symbols.resize(symbol_vec_size);
    //i guess in our case i is just our symbols
    for(uint16_t i = 0; i<code_lengths.size(); i++) {
        uint16_t len = code_lengths[i];
        if(len > 0 && len <= max_code_length) {
            uint16_t pos = start_index[len] + placed[len]; //position in the symbol table for current symbol
            //if we place already the next symbol with the same size is a new symbol
            symbols[pos] = i;
            placed[len] += 1; //we placed into the symbol so we move to the next slot for the next symbol
        }
    }
}

//returns one symbol at a time (symbol reader)
uint16_t huffman::decode_next_symbol(bit_reader& IDAT_reader) {
    uint32_t curr_code = 0;
    uint32_t curr_bit = 0;
    uint16_t code_len = 0;
    uint16_t error_val = 65535;

    while(code_len < max_code_length) {
        curr_bit = IDAT_reader.read_bits(1); //read one bit
        if(IDAT_reader.is_out_of_data()) {
            std::cerr << "[ERROR] symbol reader cannot read any more bits" << std::endl;
            return error_val; //arbitrary error value
        }
        curr_code = (curr_code << 1);
        curr_code |= curr_bit;
        code_len++; 

        //the abstract idea from the .h
        uint16_t code_offset = curr_code - smallest_code[code_len];
        if(code_offset < count[code_len]) {
            return symbols[start_index[code_len] + code_offset];
        }
    }

    std::cerr << "[ERROR] invalid code (exceeded max length)" << std::endl;
    return error_val;
}