#include "grid_decoder.h"

grid_decoder::grid_decoder(const image& not_cropped_img, const grid& gr) {
    if(gr.num_cols == 0 || gr.num_rows == 0 || gr.tile_size == 0) {
        std::cerr << "[ERROR] grid being decoded has dimensions of 0 " << std::endl;
        return;
    }
    double tile_size = gr.tile_size;
    uint32_t width = (uint32_t)(std::lround(gr.num_cols* tile_size) + 1); //add 1 to include the pixel boundary for the last grid line
    uint32_t height = (uint32_t)(std::lround(gr.num_rows* tile_size) + 1);
    grid_image = not_cropped_img.crop(gr.top_left.x, gr.top_left.y, width, height);
    cropped_grid = gr;
    cropped_grid.top_left = {0, 0};

    uint32_t num_cols = cropped_grid.num_cols;
    uint32_t num_rows = cropped_grid.num_rows;
    for(uint32_t y = 0; y<num_rows; y++) {
        for(uint32_t x=0; x<num_cols; x++) {
            image curr_tile = get_tile(y, x);
            sort_tiles(curr_tile);
        }
    }

    //purely for debug
    // std::cout << "TODO purely for debug delete when done testing " << std::endl;
    // for(const auto& [color, tile_count] : color_to_tiles) {
    //     std::cout << "color : " << color << " count: " << tile_count << std::endl;
    // }

    //TODO make this smarter and actually correct, for now assume that 
    //grass is most common and water is 2nd most common
    //find the horse first and then we know what the grass is since the horse is on grass
    //then we can differentiate grass and water better
    tiles.resize(tile_colors.size());
    uint32_t best_count = 0;
    uint32_t best_color = 0;
    for(const auto& [color, num_tiles] : color_to_tiles) {
        if(num_tiles > best_count) {
            best_count = num_tiles;
            best_color = color;
        }
    }
    uint32_t second_best_count = 0;
    uint32_t second_best_color = 0;
    for(const auto& [color, num_tiles] : color_to_tiles) {
        if(num_tiles > second_best_count && color != best_color) {
            second_best_count = num_tiles;
            second_best_color = color;
        }
    }
    for(size_t i = 0; i<tiles.size(); i++) {
        if(tile_colors[i] == best_color && tile_color_percentage[i] >= 0.8) {
            tiles[i] = tile_type::Grass;
        } else if (tile_colors[i] == second_best_color) {
            tiles[i] = tile_type::Water;
        } else {
            tiles[i] = tile_type::Unknown;
        }
    }

}

void grid_decoder::display_decoded_grid(const std::string& filename) {
    grid_image.display_image_ppm(filename + "/" + "step3_crop_grid");
}

image grid_decoder::get_tile(uint32_t row, uint32_t col) {
    if(row >= cropped_grid.num_rows || col >= cropped_grid.num_cols) {
        std::cerr << "[ERROR] tile requested is out of the grid bounds " << std::endl;
        return image{};
    }

    double tile_size = cropped_grid.tile_size;
    const uint32_t trim_pixels = (uint32_t)std::lround(tile_size * 0.03); //0.03 is arbitrary but scales with image size
    point tile_top_left = {(uint32_t)std::lround(col*tile_size), (uint32_t)std::lround(row*tile_size)};

    //width is 2*trim smaller since we trim both sides lol
    image tile = grid_image.crop(tile_top_left.x + trim_pixels, tile_top_left.y + trim_pixels, std::lround(tile_size)+1 - 2*trim_pixels, std::lround(tile_size)+1 - 2*trim_pixels);

    return tile;
}

void grid_decoder::sort_tiles(const image& tile) {
    majority_color_data best_color_and_percentage = find_top_color_and_percent(tile);
    tile_colors.push_back(best_color_and_percentage.top_color);
    color_to_tiles[best_color_and_percentage.top_color]++; 
    tile_color_percentage.push_back(best_color_and_percentage.percent);
}

grid_decoder::majority_color_data grid_decoder::find_top_color_and_percent(const image& tile) {
    std::unordered_map<uint32_t, uint32_t> color_to_counts; //count pixels of same color in a map
    for(uint32_t y = 0; y<tile.get_height(); y++) {
        for(uint32_t x=0; x<tile.get_width(); x++) {
            pixel curr_pixel = tile.get_pixel(x, y);
            uint32_t pixel_RGB = (curr_pixel.R << 16) | (curr_pixel.G << 8) | curr_pixel.B; 
            color_to_counts[pixel_RGB]++;
        }
    }
    if(color_to_counts.empty()) {
        std::cerr << "[ERROR] find top color map is empty " << std::endl;
        return {0xFFFFFFFF, 0}; //error value for color
    }

    uint32_t best_count = 0;
    uint32_t best_color = 0;
    for(const auto& [color, count] : color_to_counts) {
        if(count > best_count) {
            best_count = count;
            best_color = color;
        }
    }

    //second loop to find the percentage of colors "close enough" to best color
    uint32_t matching = 0;
    for(const auto& [color, count] : color_to_counts) {
        if(is_close(color, best_color)) { //pick 12 arbitrarily for colors being close
            matching += count;
        }
    }
    double percent = (double) matching / ((double) tile.get_width() * tile.get_height());
    return {best_color, percent};
}

bool grid_decoder::is_close(uint32_t color1, uint32_t color2) {
    const int tolerance = 12;
    const int color1_R = (color1 >> 16) & 0xFF;
    const int color1_G = (color1 >> 8) & 0xFF;
    const int color1_B = (color1) & 0xFF;

    const int color2_R = (color2 >> 16) & 0xFF;
    const int color2_G = (color2 >> 8) & 0xFF;
    const int color2_B = (color2) & 0xFF;
    return std::abs(color1_R - color2_R) <= tolerance && std::abs(color1_G - color2_G) <= tolerance && std::abs(color1_B - color2_B) <= tolerance;
}

void grid_decoder::draw_map() {
    uint32_t num_cols = cropped_grid.num_cols;
    std::string map_to_draw = "";
    for(uint32_t y = 0; y<cropped_grid.num_rows; y++) {
        for(uint32_t x = 0; x<num_cols; x++) {
            char curr_char = ' ';
            if(tiles[y*num_cols + x] == tile_type::Grass) {
                curr_char = '.';
            } else if(tiles[y*num_cols + x] == tile_type::Water) {
                curr_char = '~';
            } else {
                curr_char = '?';
            }
            map_to_draw.push_back(curr_char);
            map_to_draw.push_back(' '); //for formatting
        }
        map_to_draw.push_back('\n');
    }
    std::cout << map_to_draw << std::endl;
}
