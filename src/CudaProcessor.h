#ifndef CUDA_PROCESSOR_H
#define CUDA_PROCESSOR_H

#include "Image.h"

// CUDA processor for applying Gaussian blur filter to images.
// Manages GPU memory allocation and kernel execution.
class CudaProcessor {
 public:
    CudaProcessor();
    ~CudaProcessor();

    // Applies Gaussian blur filter to the input image using CUDA.
    // Returns a new Image object with the processed result.
    // Caller is responsible for deleting the returned Image.
    Image* applyGaussianBlur(const Image& input_image);

 private:
    // Checks for CUDA errors and exits on failure.
    void checkCudaError(const char* msg);
};

#endif  // CUDA_PROCESSOR_H 
