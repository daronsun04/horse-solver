#include "grid_finder.h"

grid_finder::grid_finder(const image& im_with_grid) {
    im_width = im_with_grid.get_width();
    im_height = im_with_grid.get_height();
    gray_data.resize((size_t)im_width*(size_t)im_height, 0);
    for(uint32_t y = 0; y<im_height; y++) {
        for(uint32_t x = 0; x<im_width; x++) {
            pixel curr_pixel = im_with_grid.get_pixel(x, y);
            gray_data[y*im_width + x] = ((int)curr_pixel.R + (int)curr_pixel.G + (int)curr_pixel.B)/3; //take the avg of rgb for grayscale
        }
    }
}

//note if rgb are equal, that's gray lowkey 
void grid_finder::display_gray_via_image(std::string file_name) {
    std::vector<uint8_t> gray_tripled(3*gray_data.size(), 0);
    for(size_t i = 0; i<gray_data.size(); i++) {
        gray_tripled[3*i] = gray_data[i]; //R
        gray_tripled[3*i+1] = gray_data[i]; //G
        gray_tripled[3*i+2] = gray_data[i]; //B
    }
    image gray_image = image(im_width, im_height, gray_tripled);
    gray_image.display_image_ppm(file_name);
}