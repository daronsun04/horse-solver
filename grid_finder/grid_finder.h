#pragma once
#include "../image/image.h"
#include <vector>
#include <cstdint>
#include <string>

class grid_finder {
    public:
        grid_finder(const image& im_with_grid);
        void display_gray_via_image(std::string file_name);
    private:
        std::vector<uint8_t> gray_data;
        uint32_t im_width;
        uint32_t im_height;
};