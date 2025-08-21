//GPT-4o-mini DATASET v1.0 Category: Image to ASCII art converter ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ASCII_CHARS "@%#*+=-:. "
#define MAX_WIDTH 100
#define MAX_HEIGHT 100

void grayscale(unsigned char *image, int width, int height);
void convert_to_ascii(unsigned char *image, int width, int height);
void load_image(const char *filename, unsigned char *image, int *width, int *height);

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <image_file>\n", argv[0]);
        return 1;
    }

    unsigned char image[MAX_WIDTH * MAX_HEIGHT * 3]; // RGB image buffer
    int width, height;

    load_image(argv[1], image, &width, &height);
    grayscale(image, width, height);
    convert_to_ascii(image, width, height);

    return 0;
}

// Function to load an image (stub for demonstration purposes)
void load_image(const char *filename, unsigned char *image, int *width, int *height) {
    // Placeholder for image loading logic.
    // For a real application, you'd need to use a library such as stb_image to read image files.
    
    // Dummy values for demo; real image loading code would go here.
    *width = 8; // example width
    *height = 8; // example height

    // Sample pixel data for a simple 8x8 image (grayscale)
    unsigned char sample_image[64] = {
        255, 0, 0, 0, 255, 255, 255, 0,
        0, 255, 0, 255, 127, 127, 0, 255,
        0, 0, 255, 255, 255, 0, 0, 0,
        127, 127, 127, 127, 127, 127, 0, 0,
        255, 255, 0, 0, 255, 0, 255, 255,
        255, 255, 255, 255, 0, 0, 0, 0,
        0, 0, 255, 0, 255, 255, 127, 127,
        0, 0, 255, 0, 0, 255, 255, 255
    };

    memcpy(image, sample_image, 64); // Copy sample data to our image buffer
}

// Function to convert an image to grayscale
void grayscale(unsigned char *image, int width, int height) {
    for (int i = 0; i < width * height; i++) {
        unsigned char r = image[i * 3];
        unsigned char g = image[i * 3 + 1];
        unsigned char b = image[i * 3 + 2];

        // Calculate the grayscale value
        unsigned char gray = (r + g + b) / 3;
        image[i * 3] = image[i * 3 + 1] = image[i * 3 + 2] = gray; // Set RGB to gray
    }
}

// Function to convert grayscale image to ASCII art
void convert_to_ascii(unsigned char *image, int width, int height) {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            unsigned char gray = image[(y * width + x) * 3];
            int index = gray * (strlen(ASCII_CHARS) - 1) / 255; // Scale gray value to ASCII character range
            putchar(ASCII_CHARS[index]);
        }
        putchar('\n'); // Newline at the end of each row
    }
}