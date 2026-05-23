# Image Filter Processor

A C++ image processing project that applies basic image transformations and filters to BMP images.

## Overview

This project demonstrates fundamental image processing techniques implemented in C++. The program reads BMP image files, performs transformations, and outputs modified images after applying filters and processing operations.

The project was built to strengthen understanding of:
- File handling in C++
- Bitmap image structures
- Pixel-level image manipulation
- Image transformation algorithms
- Memory management and processing workflows

## Features

- BMP image file processing
- Image rotation functionality
- Pixel manipulation operations
- Filter-based image transformations
- Output image generation
- Command-line execution workflow

## Technologies Used

- C++
- Bitmap (BMP) image processing
- File I/O
- Image transformation algorithms

## Project Structure

- `suliman_main.cpp` → Main image processing logic
- `other.cpp` → Additional helper functions and processing utilities
- `sample.bmp` → Example input image
- `rotated_image.png` → Example processed output
- `sample_images/` → Additional sample image assets

## How It Works

The program:
1. Reads bitmap image data from an input file
2. Processes image pixels using transformation logic
3. Applies image modifications and filters
4. Generates processed image outputs

The project demonstrates low-level image manipulation concepts commonly used in graphics and computer vision systems.

## Running the Project

Compile the program:

```bash
g++ suliman_main.cpp other.cpp -o image_processor
```
## Program Demo

### Image Processing Menu

![Image Processing Menu](screenshots/menu-demo.png)