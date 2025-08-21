//MISTRAL-7B DATASET v1.0 Category: Pixel Art Generator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#define WIDTH 16
#define HEIGHT 16

typedef struct {
    bool pixel[WIDTH][HEIGHT];
} PixelArt;

void set_pixel(PixelArt *art, int x, int y, bool value) {
    art->pixel[x][y] = value;
}

bool get_pixel(const PixelArt *art, int x, int y) {
    return art->pixel[x][y];
}

void print_pixel_art(const PixelArt *art) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf(get_pixel(art, x, y) ? "##" : "  ");
        }
        printf("\n");
    }
}

int main() {
    PixelArt smiley;

    // Initialize the art with white background
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            set_pixel(&smiley, x, y, true);
        }
    }

    // Draw the smiley face
    for (int y = 0; y < 2; y++) {
        for (int x = 2; x < 6; x++) {
            set_pixel(&smiley, x, y, false);
        }
    }

    set_pixel(&smiley, 6, 6, false);
    set_pixel(&smiley, 6, 7, false);
    set_pixel(&smiley, 6, 8, false);

    for (int y = 10; y < HEIGHT; y++) {
        set_pixel(&smiley, 4, y, false);
        set_pixel(&smiley, 12, y, false);
    }

    // Print the generated pixel art
    print_pixel_art(&smiley);

    return 0;
}