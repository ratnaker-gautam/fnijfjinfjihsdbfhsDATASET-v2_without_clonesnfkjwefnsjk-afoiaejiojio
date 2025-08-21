//Falcon-180B DATASET v1.0 Category: Image Editor ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define HEIGHT 100
#define WIDTH 100

int main() {
    // Create a 2D array to store the image
    int image[HEIGHT][WIDTH];

    // Initialize the image with random values
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            image[y][x] = rand() % 256;
        }
    }

    // Display the original image
    printf("Original Image:\n");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%d ", image[y][x]);
        }
        printf("\n");
    }

    // Apply a filter to the image
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int r = image[y][x] >> 16;
            int g = image[y][x] >> 8 & 0xFF;
            int b = image[y][x] & 0xFF;

            int avg = (r + g + b) / 3;

            image[y][x] = avg << 16 | avg << 8 | avg;
        }
    }

    // Display the filtered image
    printf("\nFiltered Image:\n");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%d ", image[y][x]);
        }
        printf("\n");
    }

    return 0;
}