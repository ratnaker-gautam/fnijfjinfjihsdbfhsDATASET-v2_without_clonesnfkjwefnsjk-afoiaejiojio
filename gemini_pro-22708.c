//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 16
#define HEIGHT 16
#define PALETTE_SIZE 16

// Palette in RGB format
unsigned char palette[PALETTE_SIZE][3] = {
    {0x00, 0x00, 0x00}, // Black
    {0xff, 0xff, 0xff}, // White
    {0xff, 0x00, 0x00}, // Red
    {0x00, 0xff, 0x00}, // Green
    {0x00, 0x00, 0xff}, // Blue
    {0xff, 0xff, 0x00}, // Yellow
    {0x00, 0xff, 0xff}, // Cyan
    {0xff, 0x00, 0xff}, // Magenta
    {0x80, 0x80, 0x80}, // Gray
    {0xc0, 0xc0, 0xc0}, // Light Gray
    {0x40, 0x40, 0x40}, // Dark Gray
    {0x60, 0x60, 0x60}, // Medium Gray
    {0xa0, 0xa0, 0xa0}, // Silver
    {0x80, 0x00, 0x80}, // Purple
    {0x80, 0x80, 0x00}, // Olive
    {0x00, 0x80, 0x80}  // Teal
};

// Pixel art data
unsigned char pixel_art[HEIGHT][WIDTH];

// Function to generate random pixel art
void generate_pixel_art() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            pixel_art[y][x] = rand() % PALETTE_SIZE;
        }
    }
}

// Function to print pixel art to the console
void print_pixel_art() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("\x1b[48;2;%d;%d;%dm  ", palette[pixel_art[y][x]][0], palette[pixel_art[y][x]][1], palette[pixel_art[y][x]][2]);
        }
        printf("\n");
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate random pixel art
    generate_pixel_art();

    // Print pixel art to the console
    print_pixel_art();

    return 0;
}