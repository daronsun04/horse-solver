#pragma once
#include "../image/image.h"
#include <vector>
#include <cstdint>
#include <string>
#include <algorithm>
#include <cstdlib>
#include <cmath>

struct point {
    uint32_t x;
    uint32_t y;
};

struct grid {
    point top_left = {0, 0}; //the top left pixel of our grid
    double tile_size = 0; //the size of our tile (just the length of one side)
    uint32_t num_rows = 0; //rows of tiles in grid
    uint32_t num_cols = 0; //cols of tiles in grid
    point tile_center(uint32_t row, uint32_t col) const;
};

class grid_finder {
    public:
        grid_finder(const image& im_with_grid);
        void display_steps(const std::string& folder_name);
        grid get_grid();
    private:
        std::vector<uint8_t> gray_data;
        uint32_t im_width;
        uint32_t im_height;
        void display_via_image(const std::vector<uint8_t>& data, const std::string& file_name);
        std::vector<uint8_t> triple_vector(const std::vector<uint8_t>& data);
        std::vector<uint8_t> make_viewable(const std::vector<int16_t>& filtered_data);
        //for edge detection we will use a simple {1, -1} filter
        std::vector<int16_t> filtered_across; //for edge detection it's -255 to 255 so we need to treat int16_t as a byte of data but it's two bytes
        std::vector<int16_t> filtered_down;
        void filter_across();
        void filter_down();

        //after filtering data we will count how many pixels lit up per row and col
        std::vector<uint32_t> row_counts; 
        std::vector<uint32_t> col_counts;
        void get_row_col_counts();
        //store the rows and cols of grid
        std::vector<uint32_t> grid_rows;
        std::vector<uint32_t> grid_cols;

        void build_grid();
        grid im_grid = {point{0, 0}, 0, 0, 0};
};