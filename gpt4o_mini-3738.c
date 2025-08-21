//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 16
#define HEIGHT 16

typedef struct {
    unsigned char r;
    unsigned char g;
    unsigned char b;
} Color;

Color palette[] = {
    {0, 0, 0},     // Black
    {255, 255, 255}, // White
    {255, 0, 0},   // Red
    {0, 255, 0},   // Green
    {0, 0, 255},   // Blue
    {255, 255, 0}, // Yellow
    {0, 255, 255}, // Cyan
    {255, 0, 255}, // Magenta
};

void generate_pixel_art(Color image[HEIGHT][WIDTH]) {
    int shape_type = rand() % 3;
    Color fill_color = palette[rand() % (sizeof(palette) / sizeof(palette[0]))];

    switch (shape_type) {
        case 0: // Line
            for (int i = 0; i < WIDTH; i++) {
                image[HEIGHT / 2][i] = fill_color; // Horizontal line
            }
            break;
        case 1: // Rectangle
            for (int y = HEIGHT / 4; y < (HEIGHT * 3) / 4; y++) {
                for (int x = WIDTH / 4; x < (WIDTH * 3) / 4; x++) {
                    image[y][x] = fill_color; // Rectangle
                }
            }
            break;
        case 2: // Triangle
            for (int y = 0; y < HEIGHT / 2; y++) {
                for (int x = WIDTH / 2 - y; x <= WIDTH / 2 + y; x++) {
                    if (x >= 0 && x < WIDTH) {
                        image[y][x] = fill_color; // Triangle
                    }
                }
            }
            break;
    }
}

void print_pixel_art(Color image[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            Color pixel = image[y][x];
            if (pixel.r == 255 && pixel.g == 255 && pixel.b == 255)
                printf("  "); // Empty pixel
            else
                printf("\033[48;2;%d;%d;%dm  ", pixel.r, pixel.g, pixel.b); // Colored background
        }
        printf("\033[0m\n"); // Reset colors
    }
}

int main() {
    srand(time(0));
    Color image[HEIGHT][WIDTH];

    // Initialize the pixel art with a white canvas
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            image[y][x] = palette[1]; // Default to white
        }
    }

    generate_pixel_art(image);
    print_pixel_art(image);

    return 0;
}