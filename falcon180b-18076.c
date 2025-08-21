//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_COLORS 256

typedef struct {
    int r;
    int g;
    int b;
} Color;

int main() {
    srand(time(NULL));

    int screen[HEIGHT][WIDTH];
    Color palette[MAX_COLORS];
    int numColors = 0;

    for (int i = 0; i < MAX_COLORS; i++) {
        palette[i].r = rand() % 256;
        palette[i].g = rand() % 256;
        palette[i].b = rand() % 256;
        numColors++;
    }

    int pixelX = 0;
    int pixelY = 0;

    while (pixelY < HEIGHT) {
        for (int i = 0; i < WIDTH; i++) {
            int colorIndex = rand() % numColors;
            screen[pixelY][i] = colorIndex;
            palette[colorIndex].r += 1;
            palette[colorIndex].g += 1;
            palette[colorIndex].b += 1;
        }
        pixelY++;
        pixelX = (pixelX + 1) % WIDTH;
    }

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int colorIndex = screen[y][x];
            printf("#%02X%02X%02X ", palette[colorIndex].r, palette[colorIndex].g, palette[colorIndex].b);
        }
        printf("\n");
    }

    return 0;
}