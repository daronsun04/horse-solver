#include "grid_finder.h"

grid_finder::grid_finder(const image& im_with_grid) {
    im_width = im_with_grid.get_width();
    im_height = im_with_grid.get_height();
    if(im_width < 2 || im_height < 2) {
        std::cerr << "[ERROR] image is too small to have a grid" << std::endl;
        return;
    }
    gray_data.resize((size_t)im_width*(size_t)im_height, 0);
    for(uint32_t y = 0; y<im_height; y++) {
        for(uint32_t x = 0; x<im_width; x++) {
            pixel curr_pixel = im_with_grid.get_pixel(x, y);
            gray_data[y*im_width + x] = ((int)curr_pixel.R + (int)curr_pixel.G + (int)curr_pixel.B)/3; //take the avg of rgb for grayscale
        }
    }
    filter_across();
    filter_down();

    get_row_col_counts();

    //TODO eventually we want to unwarp a bad picture
    
    build_grid();
}

grid grid_finder::get_grid() {
    return im_grid;
}

void grid_finder::build_grid() {
    if(grid_cols.size() < 2 || grid_rows.size() < 2) {
        std::cerr << "[ERROR] need at least 2 grid lines in both x and y directions" <<std::endl;
        return;
    }
    im_grid.top_left = {grid_cols[0], grid_rows[0]};
    im_grid.num_cols = grid_cols.size()-1;
    im_grid.num_rows = grid_rows.size()-1;
    double tile_width = ((double)(grid_cols[grid_cols.size()-1] - grid_cols[0]))/im_grid.num_cols;
    double tile_height = ((double)(grid_rows[grid_rows.size()-1] - grid_rows[0]))/im_grid.num_rows;
    if(std::abs(tile_height - tile_width) > 1) {
        std::cerr << "[ERROR] tile height and width differ by more than a pixel" << std::endl;
        im_grid.num_cols = 0;
        im_grid.num_rows = 0;
        im_grid.tile_size = 0;
        return;
    } 
    im_grid.tile_size = tile_width;
}

const uint16_t lit_threshold = 5; //arbitrary threshold for filter comparison
const double count_factor = 0.75; //how close the count should be to max to be considered
void grid_finder::get_row_col_counts() {
    if(im_height == 0 || im_width == 0) {
        std::cerr << "[ERROR] image has 0 dimensions" << std::endl;
        return;
    }

    row_counts.resize(im_height, 0);
    col_counts.resize(im_width, 0);
    for(uint32_t y = 0; y<im_height; y++) {
        int count_in_row = 0;
        for(uint32_t x = 0; x<im_width; x++) {
            if((filtered_down[y*im_width + x]) >= lit_threshold) {
                count_in_row++;
            }
            if((filtered_across[y*im_width + x]) >= lit_threshold) {
                col_counts[x]++;
            }
        }
        row_counts[y] = count_in_row;
    }

    const uint32_t max_row_val = *(std::max_element(row_counts.begin(), row_counts.end()));
    std::cout<< "potential grid rows: ";
    for(uint32_t r = 0; r<im_height; r++) {
        if((double)row_counts[r] > max_row_val * count_factor) {
            std::cout<< " " << r << ", "; 
            grid_rows.push_back(r);
        }
    }
    std::cout << std::endl;
    const uint32_t max_col_val = *(std::max_element(col_counts.begin(), col_counts.end()));
    std::cout<< "potential grid columns: ";
    for(uint32_t c = 0; c<im_width; c++) {
        if((double)col_counts[c] > max_col_val * count_factor) {
            std::cout<< " " << c << ", "; 
            grid_cols.push_back(c);
        }
    }
    std::cout << std::endl;

    //TODO: let's cover the case where the grid is wrong (can check for even spacing and evict wrong rows or cols)
    //will come back to this
}

//note if rgb are equal, that's gray lowkey 
void grid_finder::display_via_image(const std::vector<uint8_t>& data, const std::string& file_name) {
    std::vector<uint8_t> tripled = triple_vector(data);
    image out_image = image(im_width, im_height, tripled);
    out_image.display_image_ppm(file_name);
    return;
}

std::vector<uint8_t> grid_finder::triple_vector(const std::vector<uint8_t>& data) {
    std::vector<uint8_t> tripled(3*data.size(), 0);
    for(size_t i = 0; i<data.size(); i++) {
        tripled[3*i] = data[i]; //R
        tripled[3*i+1] = data[i]; //G
        tripled[3*i+2] = data[i]; //B
    }
    return tripled;
}

std::vector<uint8_t> grid_finder::make_viewable(const std::vector<int16_t>& filtered_data) { 
    std::vector<uint8_t> viewable(filtered_data.size(), 0);
    for(size_t i = 0; i<filtered_data.size(); i++) {
        int32_t scaled = std::abs((int32_t)(filtered_data[i])*5); //times 5 to see better
        viewable[i] = (uint8_t)(std::min(scaled, 255)); //cap at 255 in case scaled too big
    }
    return viewable;
}

void grid_finder::display_steps(const std::string& folder_name) {
    //display grayscale and filtered images
    display_via_image(gray_data, folder_name+"/"+"step2a_gray");
    display_via_image(make_viewable(filtered_across), folder_name+"/"+"step2b_across");
    display_via_image(make_viewable(filtered_down), folder_name+"/"+"step2c_down");
    
    if(gray_data.empty()) {
        std::cerr << "[ERROR] gray data empty" << std::endl;
        return;
    }

    //mark where grid rows and cols were identified
    std::vector<uint8_t> marked_grayscale = triple_vector(gray_data);
    image marked_grayscale_img = image(im_width, im_height, marked_grayscale);
    if(!grid_rows.empty() && !grid_cols.empty()) {
        for(uint32_t row : grid_rows) {
            for(uint32_t x = grid_cols.front(); x <= grid_cols.back(); x++) {
                marked_grayscale_img.set_pixel(x, row, 255, 0, 0);
            }
        }
        for(uint32_t col : grid_cols) {
            for(uint32_t y = grid_rows.front(); y <= grid_rows.back(); y++) {
                marked_grayscale_img.set_pixel(col, y, 255, 0, 0);
            }
        }
    }
    marked_grayscale_img.display_image_ppm(folder_name+"/"+"step2d_marked_grid");

    //mark the middle of the tiles
    uint32_t grid_num_cols = im_grid.num_cols;
    uint32_t grid_num_rows = im_grid.num_rows;
    for(uint32_t r = 0; r<grid_num_rows; r++) {
        for(uint32_t c = 0; c<grid_num_cols; c++) {
            //this will draw a blue x in the middle of the tiles
            point center = im_grid.tile_center(r, c);
            for(double i = -5; i<5; i++) { //just so it's more visible when we look
                marked_grayscale_img.set_pixel(center.x + (double)i, center.y + (double)i, 0, 0, 255);
                marked_grayscale_img.set_pixel(center.x + (double)i, center.y - ((double)i+1.0), 0, 0, 255);
            }
        }
    }
    marked_grayscale_img.display_image_ppm(folder_name+"/"+"step2e_marked_tiles");
}

point grid::tile_center(uint32_t row, uint32_t col) const {
    return {(uint32_t)((double)(top_left.x)+((double)(col)+0.5)*tile_size), (uint32_t)((double)(top_left.y)+((double)(row)+0.5)*tile_size)};
}

void grid_finder::filter_across() { //find vertical features
    filtered_across.resize((size_t)im_width*(size_t)im_height);
    for(uint32_t y = 0; y<im_height; y++) {
        for(uint32_t x = 0; x<im_width; x++) {
            if(x == im_width-1) {
                int16_t filt_data = gray_data[y*im_width + x] - gray_data[y*im_width + x-1];
                filtered_across[y*im_width + x] = filt_data;
            } else {
                int16_t filt_data = gray_data[y*im_width + x] - gray_data[y*im_width + x+1];
                filtered_across[y*im_width + x] = filt_data;
            }
        }
    }
    return;
}

void grid_finder::filter_down() { //find horizontal features
    filtered_down.resize((size_t)im_width*(size_t)im_height);
    for(uint32_t y = 0; y<im_height; y++) {
        for(uint32_t x = 0; x<im_width; x++) {
            int16_t filt_data = (y!=im_height-1) ? gray_data[y*im_width + x] - gray_data[(y+1)*im_width + x] : gray_data[y*im_width + x] - gray_data[(y-1)*im_width + x];
            filtered_down[y*im_width + x] = filt_data;
        }
    }
    return;
}