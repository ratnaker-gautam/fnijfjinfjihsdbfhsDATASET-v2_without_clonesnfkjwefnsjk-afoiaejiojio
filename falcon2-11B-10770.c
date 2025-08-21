//Falcon2-11B DATASET v1.0 Category: Pixel Art Generator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char *argv[]) {
    int width = 100;
    int height = 100;
    int pixel_size = 5;
    int pixels[width][height];
    int i, j;
    int color = 0;

    // Set up pixel array
    for (i = 0; i < width; i++) {
        for (j = 0; j < height; j++) {
            pixels[i][j] = 0;
        }
    }

    // Draw a random pixel at (50,50)
    pixels[50][50] = 1;

    // Draw a rectangle at (0,0) with width 20 and height 20
    for (i = 0; i < 20; i++) {
        for (j = 0; j < 20; j++) {
            pixels[i][j] = 1;
        }
    }

    // Draw a triangle at (0,0) with base 10 and height 10
    for (i = 0; i < 10; i++) {
        pixels[i][20 - i] = 1;
    }

    // Draw a circle at (50,50) with radius 10
    for (i = 50 - 10; i <= 50 + 10; i++) {
        for (j = 50 - 10; j <= 50 + 10; j++) {
            if (sqrt(pow(i - 50, 2) + pow(j - 50, 2)) <= 10) {
                pixels[i - 50][j - 50] = 1;
            }
        }
    }

    // Draw a star at (50,50) with 5 points
    for (i = 0; i < 5; i++) {
        pixels[50 + i][50] = 1;
        pixels[50][50 + i] = 1;
    }

    // Print the pixel art
    for (i = 0; i < width; i++) {
        for (j = 0; j < height; j++) {
            if (pixels[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    return 0;
}