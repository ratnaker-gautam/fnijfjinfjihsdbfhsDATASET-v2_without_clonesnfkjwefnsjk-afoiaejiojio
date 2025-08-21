//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define PIXEL_SIZE 4

int main() {
    srand(time(NULL));
    int pixels[WIDTH * HEIGHT];

    // Initialize all pixels to black
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        pixels[i] = 0;
    }

    // Draw a red line
    for (int x = 0; x < WIDTH; x++) {
        pixels[(HEIGHT - 1) * WIDTH + x] = 1;
    }

    // Draw a green rectangle
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH / 2; x++) {
            pixels[y * WIDTH + x] = 2;
        }
    }

    // Draw some random blue pixels
    for (int i = 0; i < 100; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        pixels[y * WIDTH + x] = 3;
    }

    // Print the pixel art
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            switch (pixels[y * WIDTH + x]) {
                case 0:
                    printf(" ");
                    break;
                case 1:
                    printf("\x1B[31mX\x1B[0m");
                    break;
                case 2:
                    printf("\x1B[32mX\x1B[0m");
                    break;
                case 3:
                    printf("\x1B[34mX\x1B[0m");
                    break;
            }
        }
        printf("\n");
    }

    return 0;
}