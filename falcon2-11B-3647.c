//Falcon2-11B DATASET v1.0 Category: Pixel Art Generator ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <stdbool.h>
#include <limits.h>

#define PIXEL_SIZE 5
#define MAX_PIXELS 1000

void generate_pixel_art(int width, int height) {
    int i, j;
    int pixels[MAX_PIXELS][PIXEL_SIZE][PIXEL_SIZE];
    int num_pixels = width * height;

    for (i = 0; i < num_pixels; i++) {
        pixels[i][0][0] = rand() % 255;
        pixels[i][0][1] = rand() % 255;
        pixels[i][0][2] = rand() % 255;
    }

    for (i = 0; i < height; i++) {
        for (j = 0; j < width; j++) {
            printf(" ");
            for (int k = 0; k < PIXEL_SIZE; k++) {
                printf("%d", pixels[i * width + j][k * PIXEL_SIZE + 0]);
            }
            printf(" \n");
        }
    }
}

int main() {
    int width = 10;
    int height = 10;
    int num_colors = 3;

    srand(time(NULL));

    for (int i = 0; i < num_colors; i++) {
        int r = rand() % 255;
        int g = rand() % 255;
        int b = rand() % 255;
        printf("Color %d: %d, %d, %d\n", i, r, g, b);
    }

    generate_pixel_art(width, height);

    return 0;
}