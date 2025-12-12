# Proof of Execution Artifacts

This document describes the proof of execution artifacts for the CUDA Image Processing Pipeline project.

## Artifacts Overview

The proof of execution package contains:

1. **Execution Log** (`output/logs/execution.log`)
   - Complete log of all processed images
   - Processing statistics and summary
   - Evidence of successful execution

2. **Processed Images** (`output/processed_images/`)
   - 39 processed images from the USC SIPI dataset
   - All images have been successfully processed with Gaussian blur filter
   - Images are saved in PNG format (grayscale)

3. **Sample Before/After Comparisons**
   - Input images: Located in `data/input_images/` (not included in artifacts due to size)
   - Output images: Located in `output/processed_images/full/`
   - All 39 images from the dataset have been processed

## Dataset Processed

- **Dataset**: USC SIPI Miscellaneous Volume
- **Total Images**: 39
- **Image Sizes**: 256×256 to 1024×1024 pixels
- **Format**: PNG (grayscale)
- **Processing**: Gaussian blur filter (3×3 kernel)

## Processed Image List

All 39 images have been successfully processed:

1. 4.1.01.png through 4.1.08.png (8 images)
2. 4.2.01.png, 4.2.03.png, 4.2.05.png, 4.2.06.png, 4.2.07.png (5 images)
3. 5.1.09.png through 5.1.14.png (6 images)
4. 5.2.08.png, 5.2.09.png, 5.2.10.png (3 images)
5. 5.3.01.png, 5.3.02.png (2 images)
6. 7.1.01.png through 7.1.10.png (10 images)
7. 7.2.01.png (1 image)
8. boat.512.png, gray21.512.png, house.png, ruler.512.png (4 images)

## Verification

To verify the execution:

1. Check `output/logs/execution.log` for processing details
2. Compare input images (if available) with output images in `output/processed_images/full/`
3. All processed images should show visible Gaussian blur effect
4. Image dimensions should match original (no resizing performed)

## Notes

- The Gaussian blur filter uses a 3×3 kernel with normalized weights
- Edge pixels are preserved (no blur applied to edges)
- All processing was performed on GPU using CUDA kernels
- Images are processed as grayscale (single channel)

