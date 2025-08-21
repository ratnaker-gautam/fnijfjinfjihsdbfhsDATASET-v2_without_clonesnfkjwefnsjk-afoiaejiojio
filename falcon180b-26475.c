//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_COLOR 256

typedef struct {
    int x, y;
    int r, g, b;
} Pixel;

Pixel *pixels = NULL;
int pixel_count = 0;

void init_pixels() {
    pixels = (Pixel *)malloc(WIDTH * HEIGHT * sizeof(Pixel));
    if (pixels == NULL) {
        printf("Failed to allocate memory for pixels.\n");
        exit(1);
    }
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        pixels[i].r = 0;
        pixels[i].g = 0;
        pixels[i].b = 0;
    }
}

void set_pixel(int x, int y, int r, int g, int b) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
        return;
    }
    pixels[y * WIDTH + x].r = r;
    pixels[y * WIDTH + x].g = g;
    pixels[y * WIDTH + x].b = b;
}

void generate_image(const char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        printf("Failed to open file %s for writing.\n", filename);
        exit(1);
    }
    fprintf(fp, "P6\n%d %d\n%d\n", WIDTH, HEIGHT, MAX_COLOR);
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        int r = pixels[i].r;
        int g = pixels[i].g;
        int b = pixels[i].b;
        fprintf(fp, "%c%c%c", r, g, b);
    }
    fclose(fp);
}

int main() {
    init_pixels();
    set_pixel(0, 0, 255, 0, 0);
    set_pixel(WIDTH - 1, 0, 0, 255, 0);
    set_pixel(0, HEIGHT - 1, 0, 0, 255);
    set_pixel(WIDTH - 1, HEIGHT - 1, 255, 255, 255);
    generate_image("image.png");
    return 0;
}