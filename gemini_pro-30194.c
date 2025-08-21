//GEMINI-pro DATASET v1.0 Category: Image Editor ; Style: grateful
#include <stdio.h>
#include <stdlib.h>

// Define the image dimensions
#define WIDTH 320
#define HEIGHT 240

// Declare the image data
unsigned char image[WIDTH * HEIGHT];

// Define the color palette
unsigned char palette[] = {
    0x00, 0x00, 0x00, // Black
    0xFF, 0xFF, 0xFF, // White
    0xFF, 0x00, 0x00, // Red
    0x00, 0xFF, 0x00, // Green
    0x00, 0x00, 0xFF, // Blue
};

// Main function
int main() {
    // Initialize the image data
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        image[i] = 0;
    }

    // Draw a circle in the center of the image
    int centerX = WIDTH / 2;
    int centerY = HEIGHT / 2;
    int radius = 50;
    for (int y = centerY - radius; y <= centerY + radius; y++) {
        for (int x = centerX - radius; x <= centerX + radius; x++) {
            if ((x - centerX) * (x - centerX) + (y - centerY) * (y - centerY) <= radius * radius) {
                image[y * WIDTH + x] = 1;
            }
        }
    }

    // Save the image to a file
    FILE *fp = fopen("image.bmp", "wb");
    if (fp == NULL) {
        printf("Error: could not open file for writing\n");
        return 1;
    }

    // Write the BMP header
    unsigned char header[] = {
        0x42, 0x4D, // Magic number
        0x36, 0x4A, 0x00, 0x00, // File size (36 bytes)
        0x00, 0x00, 0x00, 0x00, // Reserved
        0x36, 0x4A, 0x00, 0x00, // Offset to image data (36 bytes)
        0x28, 0x00, 0x00, 0x00, // Header size (28 bytes)
        0x00, 0x00, 0x00, 0x00, // Image width
        0x00, 0x00, 0x00, 0x00, // Image height
        0x01, 0x00, // Number of color planes
        0x08, 0x00, // Number of bits per pixel
        0x00, 0x00, 0x00, 0x00, // Compression type
        0x00, 0x00, 0x00, 0x00, // Image size
        0x00, 0x00, 0x00, 0x00, // Horizontal resolution
        0x00, 0x00, 0x00, 0x00, // Vertical resolution
        0x00, 0x00, 0x00, 0x00, // Number of colors in palette
        0x00, 0x00, 0x00, 0x00, // Number of important colors
    };

    // Write the palette data
    fwrite(palette, sizeof(palette), 1, fp);

    // Write the image data
    fwrite(image, sizeof(image), 1, fp);

    // Close the file
    fclose(fp);

    // Print a success message
    printf("Image saved successfully\n");

    return 0;
}