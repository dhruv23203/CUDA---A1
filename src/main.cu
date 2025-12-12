#include "Image.h"
#include "CudaProcessor.h"

#include <filesystem>
#include <iostream>
#include <string>

namespace fs = std::filesystem;

// Main entry point for the CUDA image processing pipeline.
// Processes all PNG images in the input directory and applies Gaussian blur.
int main(int argc, char** argv) {
    if (argc != 3) {
        std::cout << "Usage: ./image_processor <input_dir> <output_dir>\n";
        std::cout << "  input_dir:  Directory containing input PNG images\n";
        std::cout << "  output_dir: Directory to save processed images\n";
        return 1;
    }

    const std::string input_dir = argv[1];
    const std::string output_dir = argv[2];

    CudaProcessor processor;

    for (const auto& file : fs::directory_iterator(input_dir)) {
        if (file.path().extension() == ".png") {
            const std::string input_path = file.path().string();
            const std::string output_path = output_dir + "/" + 
                                          file.path().filename().string();
            
            std::cout << "Processing " << file.path().filename().string() 
                      << std::endl;
            
            Image input_image;
            if (!input_image.load(input_path)) {
                continue;
            }

            Image* output_image = processor.applyGaussianBlur(input_image);
            
            if (output_image) {
                if (!output_image->save(output_path)) {
                    std::cerr << "Failed to save output: " << output_path 
                              << std::endl;
                }
                delete output_image;
            }
        }
    }

    return 0;
}
