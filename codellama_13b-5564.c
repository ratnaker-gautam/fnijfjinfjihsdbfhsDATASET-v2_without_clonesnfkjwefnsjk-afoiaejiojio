//Code Llama-13B DATASET v1.0 Category: Pixel Art Generator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WIDTH 20
#define MAX_HEIGHT 20
#define MAX_COLORS 10

typedef struct {
    int r;
    int g;
    int b;
} color_t;

typedef struct {
    int x;
    int y;
    color_t color;
} pixel_t;

void print_pixel(pixel_t pixel) {
    printf("\033[38;2;%d;%d;%dm  \033[0m", pixel.color.r, pixel.color.g, pixel.color.b);
}

void generate_pixels(pixel_t pixels[MAX_WIDTH][MAX_HEIGHT]) {
    srand(time(NULL));

    for (int y = 0; y < MAX_HEIGHT; y++) {
        for (int x = 0; x < MAX_WIDTH; x++) {
            pixels[x][y].x = x;
            pixels[x][y].y = y;
            pixels[x][y].color.r = rand() % 256;
            pixels[x][y].color.g = rand() % 256;
            pixels[x][y].color.b = rand() % 256;
        }
    }
}

void print_pixels(pixel_t pixels[MAX_WIDTH][MAX_HEIGHT]) {
    for (int y = 0; y < MAX_HEIGHT; y++) {
        for (int x = 0; x < MAX_WIDTH; x++) {
            print_pixel(pixels[x][y]);
        }
        printf("\n");
    }
}

int main() {
    pixel_t pixels[MAX_WIDTH][MAX_HEIGHT];

    generate_pixels(pixels);
    print_pixels(pixels);

    return 0;
}