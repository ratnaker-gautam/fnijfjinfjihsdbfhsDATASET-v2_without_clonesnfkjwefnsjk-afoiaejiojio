//MISTRAL-7B DATASET v1.0 Category: Pixel Art Generator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 8
#define HEIGHT 8

typedef struct {
    unsigned char r;
    unsigned char g;
    unsigned char b;
} Pixel;

void initializeRandomSeed() {
    time_t seed;
    seed = time(NULL);
    srand(seed);
}

Pixel generateRandomPixel() {
    Pixel randomPixel;
    randomPixel.r = rand() % 256;
    randomPixel.g = rand() % 256;
    randomPixel.b = rand() % 256;
    return randomPixel;
}

void fillGrid(Pixel grid[WIDTH][HEIGHT]) {
    int x, y;

    for (x = 0; x < WIDTH; x++) {
        for (y = 0; y < HEIGHT; y++) {
            grid[x][y] = generateRandomPixel();
        }
    }
}

void printPixelArt(Pixel grid[WIDTH][HEIGHT]) {
    int x, y;

    for (x = 0; x < WIDTH; x++) {
        for (y = 0; y < HEIGHT; y++) {
            printf("%d %d %d ", grid[x][y].r, grid[x][y].g, grid[x][y].b);
        }
        printf("\n");
    }
}

int main() {
    Pixel grid[WIDTH][HEIGHT];

    initializeRandomSeed();
    fillGrid(grid);
    printPixelArt(grid);

    return 0;
}