//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 640
#define HEIGHT 480
#define PIXEL_SIZE 4
#define NUM_PIXELS (WIDTH * HEIGHT)
#define MAX_COLORS 256

typedef struct {
    int r;
    int g;
    int b;
} Color;

typedef struct {
    int x;
    int y;
    Color color;
} Pixel;

Pixel pixels[NUM_PIXELS];
Color palette[MAX_COLORS];
int num_colors = 0;

void init_palette() {
    palette[num_colors++] = (Color) { 0, 0, 0 };
    palette[num_colors++] = (Color) { 255, 0, 0 };
    palette[num_colors++] = (Color) { 0, 255, 0 };
    palette[num_colors++] = (Color) { 0, 0, 255 };
    palette[num_colors++] = (Color) { 255, 255, 0 };
    palette[num_colors++] = (Color) { 255, 0, 255 };
    palette[num_colors++] = (Color) { 0, 255, 255 };
    palette[num_colors++] = (Color) { 255, 255, 255 };
}

void init_pixels() {
    srand(time(NULL));
    for (int i = 0; i < NUM_PIXELS; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        pixels[i].x = x;
        pixels[i].y = y;
        pixels[i].color = palette[rand() % num_colors];
    }
}

void draw_pixel(int x, int y, Color color) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        int index = y * WIDTH + x;
        pixels[index].color = color;
    }
}

void draw_pixels() {
    for (int i = 0; i < NUM_PIXELS; i++) {
        draw_pixel(pixels[i].x, pixels[i].y, pixels[i].color);
    }
}

int main() {
    init_palette();
    init_pixels();
    draw_pixels();

    return 0;
}