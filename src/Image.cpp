#include "Image.h"

#define STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "../include/stb_image.h"
#include "../include/stb_image_write.h"

#include <iostream>

Image::Image() : width_(0), height_(0), channels_(0), 
                 data_(nullptr), owns_data_(false) {}

Image::~Image() {
    if (data_) {
        if (owns_data_) {
            delete[] data_;
        } else {
            stbi_image_free(data_);
        }
    }
}

bool Image::load(const std::string& filepath) {
    if (data_) {
        if (owns_data_) {
            delete[] data_;
        } else {
            stbi_image_free(data_);
        }
        data_ = nullptr;
    }

    // Load as grayscale (1 channel)
    data_ = stbi_load(filepath.c_str(), &width_, &height_, &channels_, 1);
    if (!data_) {
        std::cerr << "Failed to load image: " << filepath << std::endl;
        return false;
    }
    owns_data_ = false;
    return true;
}

bool Image::save(const std::string& filepath) const {
    if (!data_) {
        return false;
    }
    return stbi_write_png(filepath.c_str(), width_, height_, 1, 
                         data_, width_) != 0;
}

void Image::setData(unsigned char* new_data, int new_width, 
                   int new_height, int new_channels) {
    if (data_) {
        if (owns_data_) {
            delete[] data_;
        } else {
            stbi_image_free(data_);
        }
    }
    data_ = new_data;
    width_ = new_width;
    height_ = new_height;
    channels_ = new_channels;
    owns_data_ = true;
}
