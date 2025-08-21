//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define WIDTH 320
#define HEIGHT 200

int main() {
    // Create a 2D array to store the pixel data
    uint8_t pixels[HEIGHT][WIDTH];

    // Initialize the pixel data to white
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            pixels[y][x] = 255;
        }
    }

    // Draw a circle in the center of the image
    int radius = 50;
    for (int y = -radius; y <= radius; y++) {
        for (int x = -radius; x <= radius; x++) {
            if (x * x + y * y <= radius * radius) {
                pixels[y + HEIGHT / 2][x + WIDTH / 2] = 0;
            }
        }
    }

    // Draw a line from the top left corner to the bottom right corner
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (y == x) {
                pixels[y][x] = 0;
            }
        }
    }

    // Draw a rectangle in the top left corner
    int rect_width = 50;
    int rect_height = 50;
    for (int y = 0; y < rect_height; y++) {
        for (int x = 0; x < rect_width; x++) {
            pixels[y][x] = 0;
        }
    }

    // Write the pixel data to a PPM file
    FILE *fp = fopen("pixel_art.ppm", "wb");
    if (fp == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    fprintf(fp, "P3\n%d %d\n255\n", WIDTH, HEIGHT);
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            fprintf(fp, "%d %d %d ", pixels[y][x], pixels[y][x], pixels[y][x]);
        }
    }

    fclose(fp);

    return EXIT_SUCCESS;
}