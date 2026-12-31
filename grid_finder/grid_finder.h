#pragma once
#include "../image/image.h"
#include <vector>
#include <cstdint>
#include <string>
#include <algorithm>
#include <cstdlib>

class grid_finder {
    public:
        grid_finder(const image& im_with_grid);
        void display_steps(const std::string& folder_name);
    private:
        std::vector<uint8_t> gray_data;
        uint32_t im_width;
        uint32_t im_height;
        void display_via_image(const std::vector<uint8_t>& data, const std::string& file_name);
        std::vector<uint8_t> make_viewable(const std::vector<int16_t>& filtered_data);
        //for edge detection we will use a simple {1, -1} filter
        std::vector<int16_t> filtered_across; //for edge detection it's -255 to 255 so we need to treat int16_t as a byte of data but it's two bytes
        std::vector<int16_t> filtered_down;
        void filter_across();
        void filter_down();
};