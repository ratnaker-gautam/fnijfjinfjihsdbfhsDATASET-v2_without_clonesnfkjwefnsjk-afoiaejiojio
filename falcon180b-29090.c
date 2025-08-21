//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50
#define MAX_COLOR 256

// RGB color struct
typedef struct {
    int r;
    int g;
    int b;
} Color;

// Pixel struct
typedef struct {
    int x;
    int y;
    Color color;
} Pixel;

// Function to randomize RGB values for color
void random_color(Color* color) {
    color->r = rand() % MAX_COLOR;
    color->g = rand() % MAX_COLOR;
    color->b = rand() % MAX_COLOR;
}

// Function to print pixel
void print_pixel(Pixel pixel) {
    printf("\x1B[38;2;%d;%d;%dm ", pixel.color.r, pixel.color.g, pixel.color.b);
}

// Function to clear console
void clear_console() {
    printf("\x1B[H\x1B[2J");
}

// Function to generate random pixel art
void generate_pixel_art(Pixel* pixels, int count) {
    srand(time(NULL));

    for (int i = 0; i < count; i++) {
        random_color(&pixels[i].color);
        pixels[i].x = rand() % WIDTH;
        pixels[i].y = rand() % HEIGHT;
    }
}

// Function to print pixel art
void print_pixel_art(Pixel* pixels, int count) {
    clear_console();

    for (int i = 0; i < count; i++) {
        print_pixel(pixels[i]);
    }
}

int main() {
    // Initialize pixel array
    Pixel pixels[100];

    // Generate pixel art
    generate_pixel_art(pixels, 100);

    // Print pixel art
    print_pixel_art(pixels, 100);

    return 0;
}