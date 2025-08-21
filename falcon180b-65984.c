//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 640
#define HEIGHT 480
#define PIXEL_SIZE 2
#define MAX_COLORS 256

typedef struct {
    int r, g, b;
} Color;

Color palette[MAX_COLORS];
int num_colors;
int image[HEIGHT][WIDTH];

void init_palette() {
    int i;
    for (i = 0; i < MAX_COLORS; i++) {
        palette[i].r = rand() % 256;
        palette[i].g = rand() % 256;
        palette[i].b = rand() % 256;
    }
    num_colors = MAX_COLORS;
}

void generate_image() {
    int x, y;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            image[y][x] = rand() % num_colors;
        }
    }
}

void draw_pixel(int x, int y, int color) {
    int r = (color & 0xFF0000) >> 16;
    int g = (color & 0x00FF00) >> 8;
    int b = color & 0x0000FF;
    int i, j;
    for (i = 0; i < PIXEL_SIZE; i++) {
        for (j = 0; j < PIXEL_SIZE; j++) {
            printf("\033[38;2;%d;%d;%dm ", r, g, b);
        }
    }
}

void print_image() {
    int x, y;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            draw_pixel(x * PIXEL_SIZE, y * PIXEL_SIZE, image[y][x]);
        }
    }
}

int main() {
    srand(time(NULL));
    init_palette();
    generate_image();
    print_image();
    return 0;
}