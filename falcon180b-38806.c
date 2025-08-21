//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_SIZE 1000
#define MAX_COLORS 256

typedef struct {
    int x, y;
    int r, g, b;
} Pixel;

Pixel *generate_pixels(int width, int height, int num_colors) {
    Pixel *pixels = malloc(sizeof(Pixel) * width * height);
    int i, j, k, color_index;
    for (i = 0; i < height; i++) {
        for (j = 0; j < width; j++) {
            color_index = rand() % num_colors;
            pixels[i * width + j].r = (color_index >> 16) & 0xFF;
            pixels[i * width + j].g = (color_index >> 8) & 0xFF;
            pixels[i * width + j].b = color_index & 0xFF;
        }
    }
    return pixels;
}

void draw_pixels(Pixel *pixels, int width, int height) {
    int i, j;
    for (i = 0; i < height; i++) {
        for (j = 0; j < width; j++) {
            printf("%02X%02X%02X ", pixels[i * width + j].r, pixels[i * width + j].g, pixels[i * width + j].b);
        }
        printf("\n");
    }
}

int main() {
    int width, height, num_colors;
    printf("Enter the width of the image: ");
    scanf("%d", &width);
    printf("Enter the height of the image: ");
    scanf("%d", &height);
    printf("Enter the number of colors: ");
    scanf("%d", &num_colors);

    Pixel *pixels = generate_pixels(width, height, num_colors);
    draw_pixels(pixels, width, height);

    free(pixels);
    return 0;
}