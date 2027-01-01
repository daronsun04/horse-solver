#pragma once
#include "../image/image.h"
#include "../grid_finder/grid_finder.h"
#include <cmath>
#include <string>
#include <unordered_map>

enum class tile_type {
    Grass,
    Water,
    Horse,
    Unicorn,
    Apple,
    Cherry,
    Bees,
    Portal,
    Unknown
};
class grid_decoder {
    public:
        grid_decoder(const image& not_cropped_img, const grid& gr);

        void display_decoded_grid(const std::string& filename);
        image get_tile(uint32_t row, uint32_t col); //takes a row and column in the grid and returns tile as small image
        void draw_map();
    private:
        image grid_image;
        grid cropped_grid;

        void sort_tiles(const image& tile);
        struct majority_color_data {
            uint32_t top_color;
            double percent;
        };
        majority_color_data find_top_color_and_percent(const image& tile);
        
        std::unordered_map<uint32_t, uint32_t> color_to_tiles; //colors (RGB) mapped to how many tiles have them 
        std::vector<uint32_t> tile_colors; //most popular color in tile
        std::vector<double> tile_color_percentage; //percentage of most popular color in tile
        bool is_close(uint32_t color1, uint32_t color2);

        std::vector<tile_type> tiles; //tile (row, col) is at row * num_cols + col
};