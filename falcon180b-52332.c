//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_COLORS 256
#define MAX_PIXELS WIDTH * HEIGHT

typedef struct {
    int r;
    int g;
    int b;
} Color;

Color palette[MAX_COLORS];
int numColors;
int image[MAX_PIXELS];

void initPalette() {
    srand(time(NULL));
    for (int i = 0; i < MAX_COLORS; i++) {
        palette[i].r = rand() % 256;
        palette[i].g = rand() % 256;
        palette[i].b = rand() % 256;
    }
    numColors = MAX_COLORS;
}

void generateImage() {
    for (int i = 0; i < MAX_PIXELS; i++) {
        image[i] = rand() % numColors;
    }
}

void printImage() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int index = y * WIDTH + x;
            printf("%d ", image[index]);
        }
        printf("\n");
    }
}

int main() {
    initPalette();
    generateImage();
    printImage();

    return 0;
}