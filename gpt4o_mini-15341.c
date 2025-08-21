//GPT-4o-mini DATASET v1.0 Category: Image to ASCII art converter ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define WIDTH 100
#define HEIGHT 50
#define ASCII_CHARS " .:-=+*%@#"

// Function to compute the brightness of a pixel
float get_pixel_brightness(uint8_t r, uint8_t g, uint8_t b) {
    return (0.3 * r + 0.59 * g + 0.11 * b) / 255.0; // Luma formula
}

// Function to map brightness to ASCII characters
char map_brightness_to_ascii(float brightness) {
    int index = (int)(brightness * (strlen(ASCII_CHARS) - 1));
    return ASCII_CHARS[index];
}

// Function to convert an RGB image to ASCII art
void image_to_ascii(const char *image_path) {
    FILE *image_file = fopen(image_path, "rb");
    if (!image_file) {
        fprintf(stderr, "Error: Unable to open image file %s\n", image_path);
        exit(EXIT_FAILURE);
    }

    // Load image data here (for demonstration we'll use a stub)
    // In practical scenarios, you could use a library like libpng or stb_image
    uint8_t image_data[WIDTH * HEIGHT * 3];
    
    // Example mock data: Filling with a gradient for demonstration
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            image_data[(y * WIDTH + x) * 3 + 0] = (x % 256); // Red
            image_data[(y * WIDTH + x) * 3 + 1] = (y % 256); // Green
            image_data[(y * WIDTH + x) * 3 + 2] = ((x + y) % 256); // Blue
        }
    }

    // Convert image to ASCII art
    printf("ASCII Art of the Image:\n");
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            // Fetch pixel values
            uint8_t r = image_data[(y * WIDTH + x) * 3 + 0];
            uint8_t g = image_data[(y * WIDTH + x) * 3 + 1];
            uint8_t b = image_data[(y * WIDTH + x) * 3 + 2];

            // Calculate brightness
            float brightness = get_pixel_brightness(r, g, b);
            
            // Map brightness to an ASCII character
            char ascii_char = map_brightness_to_ascii(brightness);
            putchar(ascii_char);
        }
        putchar('\n');
    }

    fclose(image_file);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <image_path>\n", argv[0]);
        return EXIT_FAILURE;
    }

    image_to_ascii(argv[1]);

    return EXIT_SUCCESS;
}