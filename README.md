# CUDA Image Processing Pipeline

## Project Overview

This project implements a high-performance image processing pipeline utilizing NVIDIA CUDA for massive parallelism. It applies Gaussian blur filters to large-scale grayscale datasets, demonstrating efficient GPU acceleration. The architecture is designed with modularity in mind, cleanly separating image I/O operations from the high-performance CUDA processing kernels.

The implementation uses a 3×3 Gaussian kernel with normalized weights `{{1,2,1}, {2,4,2}, {1,2,1}}` to apply smooth blurring effects to grayscale images. All processing is performed on the GPU using CUDA kernels, enabling efficient parallel processing of large image datasets.

---

## Prerequisites

- **NVIDIA GPU** with CUDA support
- **CUDA Toolkit** (version 10.0 or higher)
- **C++17 compatible compiler** (nvcc)
- **Linux or compatible system** (CUDA support on macOS is limited)

---

## Dataset Information

The project utilizes the **USC SIPI Miscellaneous Volume** dataset, consisting of 39 high-resolution TIFF images (256×256 to 1024×1024). These have been pre-converted to PNG format to ensure compatibility with the ingestion pipeline.

---

## System Architecture

The codebase is organized as follows:

```
cuda-1-main/
├── src/                       # Source code
│   ├── main.cu                # Application entry point and orchestration
│   ├── Image.cpp/h            # Image I/O abstraction layer
│   └── CudaProcessor.cu/h     # CUDA kernel and device memory management
├── include/                   # External dependencies (stb_image)
│   ├── stb_image.h            # Image loading library
│   └── stb_image_write.h      # Image writing library
├── data/                      # Input datasets
│   └── input_images/          # Directory containing input PNG images
├── output/                    # Processed results and logs
│   ├── processed_images/      # Output directory for processed images
│   └── logs/                  # Execution logs
├── run.sh                     # Automated build and execution script
└── Makefile                   # Build configuration
```

### Code Structure

- **`main.cu`**: Entry point that parses command-line arguments, iterates through input images, and orchestrates the processing pipeline.
- **`Image.h/cpp`**: Abstraction layer for image I/O operations using the stb_image library. Handles memory management and provides a clean interface for loading/saving PNG images.
- **`CudaProcessor.h/cu`**: CUDA implementation containing the Gaussian blur kernel and device memory management. Manages GPU memory allocation, kernel launch configuration, and data transfer between host and device.

---

## Building the Project

### Manual Build

To compile the project manually:

```bash
make
```

This will compile all source files and create the `image_processor` executable.

### Clean Build

To remove compiled artifacts:

```bash
make clean
```

---

## Execution

### Automated Execution

The easiest way to build and run the pipeline:

```bash
./run.sh
```

This script:
1. Compiles the project using `make`
2. Creates necessary output directories
3. Processes all PNG images from `data/input_images/`
4. Saves processed images to `output/processed_images/`
5. Logs execution output to `output/logs/execution.log`

### Manual Execution

You can also run the executable directly with custom arguments:

```bash
./image_processor <input_dir> <output_dir>
```

#### Command Line Arguments

- **`<input_dir>`**: Path to the directory containing input PNG images
- **`<output_dir>`**: Path to the directory where processed images will be saved

#### Example

```bash
./image_processor data/input_images output/processed_images
```

The program will:
- Scan the input directory for all `.png` files
- Process each image with a Gaussian blur filter
- Save the processed images to the output directory with the same filenames
- Print progress information to stdout

---

## Output

- **Processed Images**: All processed images are saved in the output directory with the same filenames as the input images
- **Execution Log**: Detailed execution log is stored in `output/logs/execution.log`, containing processing information for each image

---

## Code Style

This project follows the **Google C++ Style Guide**:
- Consistent naming conventions (snake_case for variables, PascalCase for classes)
- Proper header guards
- Comprehensive comments and documentation
- No `using namespace std` in headers
- Const correctness where applicable
- Proper memory management

---

## Performance Considerations

- The CUDA kernel uses 16×16 thread blocks for optimal GPU utilization
- Images are processed in parallel on the GPU, providing significant speedup over CPU implementations
- Memory transfers between host and device are minimized
- Edge pixels are handled by copying original values (no blur applied to edges)

---

## Troubleshooting

**Error: `nvcc: No such file or directory`**
- Ensure CUDA Toolkit is installed and `nvcc` is in your PATH
- On Linux, you may need to add CUDA to your PATH: `export PATH=/usr/local/cuda/bin:$PATH`

**Error: `CUDA Error: ...`**
- Verify that you have an NVIDIA GPU with CUDA support
- Check that CUDA drivers are properly installed: `nvidia-smi`

**No images processed**
- Ensure input directory contains `.png` files
- Check that input directory path is correct
- Verify file permissions for reading input files and writing output files
