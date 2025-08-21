//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PIXEL_WIDTH 64
#define PIXEL_HEIGHT 64
#define PIXEL_SIZE (PIXEL_WIDTH * PIXEL_HEIGHT)

typedef struct {
    int x;
    int y;
    int color;
} Pixel;

void generate_art(Pixel* pixels) {
    int i, j;
    for (i = 0; i < PIXEL_HEIGHT; i++) {
        for (j = 0; j < PIXEL_WIDTH; j++) {
            if (i % 2 == 0 && j % 2 == 0) {
                pixels[i * PIXEL_WIDTH + j].color = 0;
            } else {
                pixels[i * PIXEL_WIDTH + j].color = 1;
            }
        }
    }
}

void print_art(Pixel* pixels) {
    int i, j;
    for (i = 0; i < PIXEL_HEIGHT; i++) {
        for (j = 0; j < PIXEL_WIDTH; j++) {
            if (pixels[i * PIXEL_WIDTH + j].color == 0) {
                printf("  ");
            } else {
                printf("██");
            }
        }
        printf("\n");
    }
}

int main() {
    Pixel* pixels = (Pixel*)malloc(PIXEL_SIZE * sizeof(Pixel));
    if (pixels == NULL) {
        printf("Error: Failed to allocate memory.\n");
        return 1;
    }
    generate_art(pixels);
    print_art(pixels);
    free(pixels);
    return 0;
}