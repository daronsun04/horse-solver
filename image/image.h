//this will be the class that defines the image outputted by the png_decoder
#pragma once
#include <cstdint>
#include <vector>
#include <iostream>
#include <fstream>
#include <string>

struct pixel {
    uint8_t R;
    uint8_t G;
    uint8_t B;
};

class image {
    public:
        image() = default;
        image(uint32_t width_, uint32_t height_, const std::vector<uint8_t>& data_);
        void display_image_ppm(std::string file_name);
        uint32_t get_width() const;
        uint32_t get_height() const;
        pixel get_pixel(uint32_t x, uint32_t y) const;
        void set_pixel(uint32_t x, uint32_t y, uint8_t R, uint8_t G, uint8_t B);
        image crop(uint32_t x_top_left, uint32_t y_top_left, uint32_t crop_width, uint32_t crop_height) const;
    private:
        std::vector<uint8_t> img;
        uint32_t width = 0;
        uint32_t height = 0;

};