#ifndef IMAGE_H
#define IMAGE_H

#include <string>

// Image class for loading and saving grayscale PNG images.
// Handles memory management for image data using stb_image library.
class Image {
 public:
    Image();
    ~Image();

    // Loads an image from the specified filepath.
    // Returns true on success, false on failure.
    bool load(const std::string& filepath);

    // Saves the image to the specified filepath.
    // Returns true on success, false on failure.
    bool save(const std::string& filepath) const;

    // Accessors for image properties.
    int getWidth() const { return width_; }
    int getHeight() const { return height_; }
    int getChannels() const { return channels_; }
    unsigned char* getData() const { return data_; }
    
    // Sets image data. Takes ownership of the provided data pointer.
    void setData(unsigned char* new_data, int new_width, 
                 int new_height, int new_channels);

 private:
    int width_;
    int height_;
    int channels_;
    unsigned char* data_;
    bool owns_data_;  // True if data_ should be deleted in destructor.
};

#endif  // IMAGE_H 
