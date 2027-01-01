#include "image.h"



image::image(uint32_t width_, uint32_t height_, const std::vector<uint8_t>& data_) {
    width = width_;
    height = height_;
    img = data_;
}

uint32_t image::get_width() const {
    return width;
}

uint32_t image::get_height() const {
    return height;
}

image image::crop(uint32_t x_top_left, uint32_t y_top_left, uint32_t crop_width, uint32_t crop_height) const {
    if(crop_width == 0 || crop_height == 0 || crop_width > width || crop_height > height || x_top_left > width - crop_width || y_top_left > height - crop_height) {
        std::cerr << "[ERROR] invalid crop parameter(s) " << std::endl;
        return image{};
    }

    std::vector<uint8_t> cropped_data((size_t)(crop_width)*crop_height*3, 0);
    image cropped_img = image(crop_width, crop_height, cropped_data);
    for(uint32_t y = 0; y<crop_height; y++) {
        for(uint32_t x = 0; x<crop_width; x++) {
            pixel curr_pixel = get_pixel(x_top_left + x, y_top_left + y);
            cropped_img.set_pixel(x, y, curr_pixel.R, curr_pixel.G, curr_pixel.B);
        }
    }
    return cropped_img;
}

pixel image::get_pixel(uint32_t x, uint32_t y) const {
    if (x>= width || y>= height) {
        std::cerr << "get pixel coordinates are out of bounds" << std::endl;
        return pixel{0, 0, 0};
    }
    const size_t idx = ((size_t)(y)*width + x)*3; //multiply by 3 since each pixel in image is 3 separate uint8_t bytes
    if(idx + 2 >= img.size()) {
        std::cerr << "get pixel RGB is cut off" << std::endl;
        return pixel{0, 0, 0};
    }

    return pixel{img[idx], img[idx+1], img[idx+2]};
}

void image::set_pixel(uint32_t x, uint32_t y, uint8_t R, uint8_t G, uint8_t B) {
    if(x >= width || y>= height) {
        std::cerr << "set pixel coordinates are out of bounds" << std::endl;
        return;
    }

    const size_t idx = ((size_t)(y) * width + x)*3; //multiply by 3 since each pixel in image is 3 separate uint8_t bytes
    if(idx + 2 >= img.size()) {
        std::cerr << "set pixel RGB is cut off" << std::endl;
        return;
    }

    img[idx] = R;
    img[idx+1] = G;
    img[idx+2] = B;
}

void image::display_image_ppm(std::string file_name) {
    file_name += ".ppm";
    std::ofstream out(file_name, std::ios::binary);
    if(!out) {
        std::cerr << "[ERROR] could not open .ppm for writing" << std::endl;
        return;
    }
    out << "P6\n" << width << " " << height << "\n255\n";
    for(size_t i = 0; i < img.size(); i++) {
        out.write((const char*)(&img[i]), 1);
        if(!out) {
            std::cerr << "[ERROR] failed while writing to .ppm" << std::endl;
            return;
        }
    }
    if(!out) {
        std::cerr << "[ERROR] failed after writing to .ppm" << std::endl;
        return;
    }
}