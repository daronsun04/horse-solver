#include "image.h"



image::image(uint32_t width_, uint32_t height_, const std::vector<uint8_t>& data_) {
    width = width_;
    height = height_;
    img = data_;
}

uint32_t image::get_width() {
    return width;
}

uint32_t image::get_height() {
    return height;
}

void image::display_image_ppm(std::string file_name) {
    file_name += ".ppm";
    std::ofstream out(file_name, std::ios::binary);
    if(!out) {
        std::cerr << "[ERROR] could not open .ppm for writing" << std::endl;
        return;
    }
    out << "P6\n" << width << " " << height << "\n255" << std::endl;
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