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
    filter_across();
    filter_down();
}

//note if rgb are equal, that's gray lowkey 
void grid_finder::display_via_image(const std::vector<uint8_t>& data, const std::string& file_name) {
    std::vector<uint8_t> tripled(3*data.size(), 0);
    for(size_t i = 0; i<data.size(); i++) {
        tripled[3*i] = data[i]; //R
        tripled[3*i+1] = data[i]; //G
        tripled[3*i+2] = data[i]; //B
    }
    image out_image = image(im_width, im_height, tripled);
    out_image.display_image_ppm(file_name);
    return;
}

std::vector<uint8_t> grid_finder::make_viewable(const std::vector<int16_t>& filtered_data) { 
    std::vector<uint8_t> viewable(filtered_data.size(), 0);
    for(size_t i = 0; i<filtered_data.size(); i++) {
        int32_t scaled = abs((int32_t)(filtered_data[i])*5); //times 5 to see better
        viewable[i] = (uint8_t)(std::min(scaled, 255)); //cap at 255 in case scaled too big
    }
    return viewable;
}

void grid_finder::display_steps(const std::string& folder_name) {
    display_via_image(gray_data, folder_name+"/"+"step2a_gray");
    display_via_image(make_viewable(filtered_across), folder_name+"/"+"step2b_across");
    display_via_image(make_viewable(filtered_down), folder_name+"/"+"step2c_down");
}

void grid_finder::filter_across() { //find vertical features
    filtered_across.resize((size_t)im_width*(size_t)im_height);
    for(uint32_t y = 0; y<im_height; y++) {
        for(uint32_t x = 0; x<im_width-1; x++) {
            int16_t filt_data = gray_data[y*im_width + x] - gray_data[y*im_width + x+1];
            filtered_across[y*im_width + x] = filt_data;
        }
    }
    return;
}

void grid_finder::filter_down() { //find horizontal features
    filtered_down.resize((size_t)im_width*(size_t)im_height);
    for(uint32_t y = 0; y<im_height; y++) {
        for(uint32_t x = 0; x<im_width; x++) {
            int16_t filt_data = (y!=im_height-1) ? gray_data[y*im_width + x] - gray_data[(y+1)*im_width + x] : 0;
            filtered_down[y*im_width + x] = filt_data;
        }
    }
    return;
}