//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100
#define PIXEL_SIZE 10

int main() {
    srand(time(NULL));

    int pixels[HEIGHT][WIDTH];

    // Initialize all pixels to black
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            pixels[i][j] = 0;
        }
    }

    // Generate some random shapes
    for (int i = 0; i < 10; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        int size = rand() % 10 + 1;
        int color = rand() % 2;

        for (int j = 0; j < size; j++) {
            for (int k = 0; k < size; k++) {
                if ((x + j >= 0 && x + j < WIDTH) &&
                    (y + k >= 0 && y + k < HEIGHT)) {
                    pixels[y + k][x + j] = color * (255 / PIXEL_SIZE);
                }
            }
        }
    }

    // Print the pixel art
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (pixels[i][j] > 0) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    return 0;
}