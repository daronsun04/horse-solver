#pragma once
#include "../image/image.h"
#include "../grid_finder/grid_finder.h"
#include <cmath>
#include <string>

class grid_decoder {
    public:
        grid_decoder(const image& not_cropped_img, const grid& gr);

        void display_decoded_grid(const std::string& filename);
        image get_tile(uint32_t row, uint32_t col); //takes a row and column in the grid and returns tile as small image
    private:
        image grid_image;
        grid cropped_grid;
};