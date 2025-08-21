//GPT-4o-mini DATASET v1.0 Category: Image to ASCII art converter ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdint.h>

#define WIDTH 100
#define HEIGHT 100

// Function Prototypes
void read_image(const char *filename, uint8_t image[HEIGHT][WIDTH][3]);
void print_ascii_art(uint8_t image[HEIGHT][WIDTH][3]);
char pixel_to_ascii(uint8_t r, uint8_t g, uint8_t b);

// ASCII characters corresponding to brightness levels
const char ascii_chars[] = "@#S%?*+;:,. ";

// Main function
int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <image_filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    uint8_t image[HEIGHT][WIDTH][3];
    read_image(argv[1], image);
    
    print_ascii_art(image);

    return EXIT_SUCCESS;
}

// Read image data from a PPM file
void read_image(const char *filename, uint8_t image[HEIGHT][WIDTH][3]) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    // PPM file header
    char format[3];
    int maxval;
    fscanf(file, "%s %*d %*d %d", format, &maxval);
    fgetc(file); // Read the newline character after maxval
    
    // Read pixel data
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            fread(image[y][x], sizeof(uint8_t), 3, file);
        }
    }
    
    fclose(file);
}

// Convert pixel RGB values to ASCII character
char pixel_to_ascii(uint8_t r, uint8_t g, uint8_t b) {
    // Calculate brightness using 0.299 R + 0.587 G + 0.114 B
    double brightness = 0.299 * r + 0.587 * g + 0.114 * b;
    int index = (int)((brightness / 255.0) * (strlen(ascii_chars) - 1));
    return ascii_chars[index];
}

// Print the ASCII art to standard output
void print_ascii_art(uint8_t image[HEIGHT][WIDTH][3]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            char ascii_char = pixel_to_ascii(image[y][x][0], image[y][x][1], image[y][x][2]);
            putchar(ascii_char);
        }
        putchar('\n'); // Move to the next line after printing a row
    }
}