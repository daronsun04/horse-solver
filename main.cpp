#include <iostream>
#include <string>
#include "png_decoder/png_decoder.h"
#include "grid_finder/grid_finder.h"

int main (int argc, char* argv[]) {
    if(argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <path_to_png>" << std::endl;
        return 1;
    }
    std::string file_path = argv[1];
    std::cout << "decoding " << file_path << std::endl;
    png_decoder decoder = png_decoder();
    image decoded_image = decoder.decode_png(file_path);
    if(decoded_image.get_height() == 0 || decoded_image.get_width() == 0) {
        std::cerr << "could not decode this png" << std::endl;
        return 1;
    }
    decoded_image.display_image_ppm("output/step1_decoded_img");
    std::cout << "see output for step 1" << std::endl;

    std::cout << "finding grid " << std::endl;
    grid_finder find_grid = grid_finder(decoded_image);
    find_grid.display_steps("output");
    std::cout << "see output for step 2" << std::endl;
    return 0;
}