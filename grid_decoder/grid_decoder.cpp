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
