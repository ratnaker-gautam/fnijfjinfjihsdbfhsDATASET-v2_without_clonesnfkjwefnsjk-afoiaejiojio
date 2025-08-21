//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100
#define MAX_COLORS 256

enum color_type {
    COLOR_TYPE_RED = 1,
    COLOR_TYPE_GREEN = 2,
    COLOR_TYPE_BLUE = 4,
    COLOR_TYPE_YELLOW = 8,
    COLOR_TYPE_CYAN = 16,
    COLOR_TYPE_MAGENTA = 32,
    COLOR_TYPE_WHITE = 64,
    COLOR_TYPE_BLACK = 128,
};

typedef struct {
    int x, y;
    enum color_type color;
} pixel;

pixel *generate_pixels(int num_pixels) {
    pixel *pixels = malloc(num_pixels * sizeof(pixel));
    if (pixels == NULL) {
        printf("Error: Out of memory.\n");
        exit(1);
    }

    srand(time(NULL));
    for (int i = 0; i < num_pixels; i++) {
        pixels[i].x = rand() % WIDTH;
        pixels[i].y = rand() % HEIGHT;
        pixels[i].color = rand() % MAX_COLORS;
    }

    return pixels;
}

void draw_pixel(pixel p) {
    int x = p.x;
    int y = p.y;
    enum color_type color = p.color;

    if (color & COLOR_TYPE_RED) {
        printf("\033[31m");
    } else {
        printf("\033[0m");
    }

    if (color & COLOR_TYPE_GREEN) {
        printf("\033[32m");
    } else {
        printf("\033[0m");
    }

    if (color & COLOR_TYPE_BLUE) {
        printf("\033[34m");
    } else {
        printf("\033[0m");
    }

    printf("\033[H");
    printf("\033[%d;%dH", y, x);
    printf("\033[0m");
}

int main() {
    int num_pixels = 1000;
    pixel *pixels = generate_pixels(num_pixels);

    for (int i = 0; i < num_pixels; i++) {
        draw_pixel(pixels[i]);
    }

    return 0;
}