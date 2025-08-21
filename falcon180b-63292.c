//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: ultraprecise
#include <stdio.h>
#include <stdbool.h>

#define WIDTH 800
#define HEIGHT 600
#define NUM_COLORS 256
#define NUM_PIXELS (WIDTH * HEIGHT)

typedef struct {
    int x, y;
    int r, g, b;
} Pixel;

Pixel pixels[NUM_PIXELS];

void generate_pixels() {
    for (int i = 0; i < NUM_PIXELS; i++) {
        int x = i % WIDTH;
        int y = i / WIDTH;
        int r = rand() % 256;
        int g = rand() % 256;
        int b = rand() % 256;
        pixels[i].x = x;
        pixels[i].y = y;
        pixels[i].r = r;
        pixels[i].g = g;
        pixels[i].b = b;
    }
}

void draw_pixel(int x, int y) {
    Pixel pixel = pixels[y * WIDTH + x];
    printf("\033[38;2;%d;%d;%dm ", pixel.r, pixel.g, pixel.b);
}

void draw_pixels() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            draw_pixel(x, y);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    generate_pixels();
    draw_pixels();
    return 0;
}