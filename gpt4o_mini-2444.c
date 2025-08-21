//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define WIDTH 16
#define HEIGHT 16

typedef struct {
    uint8_t r, g, b;
} Color;

Color colors[256];

// Function to set pixel in the canvas
void set_pixel(Color canvas[HEIGHT][WIDTH], int x, int y, Color color) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        canvas[y][x] = color;
    }
}

// Function to create a canvas filled with a color
void fill_canvas(Color canvas[HEIGHT][WIDTH], Color fill_color) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            canvas[y][x] = fill_color;
        }
    }
}

// Function to print the canvas in ASCII representation
void print_canvas(Color canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (canvas[y][x].r == 255 && canvas[y][x].g == 255 && canvas[y][x].b == 255) {
                printf("  "); // White space for white color
            } else {
                printf("##"); // Character for filled pixel
            }
        }
        printf("\n");
    }
}

// Function to initialize a color palette
void init_colors() {
    for (int i = 0; i < 256; i++) {
        colors[i].r = i % 256;    // Cycle through red
        colors[i].g = (i * 2) % 256; // Cycle through green
        colors[i].b = (i * 3) % 256; // Cycle through blue
    }
}

// Function to create a simple pixel art design
void draw_pixel_art(Color canvas[HEIGHT][WIDTH]) {
    Color black = {0, 0, 0};
    Color white = {255, 255, 255};

    // Create a simple heart shape
    fill_canvas(canvas, white);
    
    set_pixel(canvas, 6, 5, black);
    set_pixel(canvas, 7, 5, black);
    set_pixel(canvas, 5, 6, black);
    set_pixel(canvas, 8, 6, black);
    set_pixel(canvas, 4, 7, black);
    set_pixel(canvas, 9, 7, black);
    set_pixel(canvas, 3, 8, black);
    set_pixel(canvas, 10, 8, black);
    set_pixel(canvas, 2, 9, black);
    set_pixel(canvas, 11, 9, black);
    set_pixel(canvas, 3, 10, black);
    set_pixel(canvas, 10, 10, black);
    set_pixel(canvas, 4, 11, black);
    set_pixel(canvas, 9, 11, black);
    set_pixel(canvas, 5, 12, black);
    set_pixel(canvas, 8, 12, black);
    set_pixel(canvas, 6, 13, black);
    set_pixel(canvas, 7, 13, black);
}

// Main function
int main() {
    Color canvas[HEIGHT][WIDTH];

    // Initialize color palette
    init_colors();

    // Create pixel art
    draw_pixel_art(canvas);

    // Print the pixel art to the console
    print_canvas(canvas);

    return 0;
}