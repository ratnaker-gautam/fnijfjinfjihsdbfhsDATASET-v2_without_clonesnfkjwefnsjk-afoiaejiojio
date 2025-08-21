//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <string.h>

#define MAX_COLORS 256
#define MAX_PIXELS 1000

typedef struct {
    int r;
    int g;
    int b;
} Color;

Color colors[MAX_COLORS];
int numColors;

void initColors() {
    numColors = 0;
    for (int i = 0; i < MAX_COLORS; i++) {
        colors[i].r = rand() % 256;
        colors[i].g = rand() % 256;
        colors[i].b = rand() % 256;
    }
}

void generateArt(int width, int height) {
    int *pixels = malloc(width * height * sizeof(int));

    srand(time(NULL));
    initColors();

    int maxX = width - 1;
    int maxY = height - 1;

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int colorIndex = rand() % numColors;
            Color c = colors[colorIndex];

            int r = c.r * (y % (height / 2));
            int g = c.g * (x % (width / 2));
            int b = c.b * (y % (height / 2));

            pixels[y * width + x] = (r << 16) | (g << 8) | b;
        }
    }

    printf("P6\n%d %d\n255\n", width, height);

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int pixel = pixels[y * width + x];

            printf("%c%c%c", pixel >> 16 & 0xff, pixel >> 8 & 0xff, pixel & 0xff);
        }
    }

    free(pixels);
}

int main(int argc, char *argv[]) {
    int width = 800;
    int height = 600;

    generateArt(width, height);

    return 0;
}