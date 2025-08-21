//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100
#define PIXEL_SIZE 10

int main() {
    srand(time(NULL)); // Seed the random number generator with the current time

    // Create a 2D array to represent the pixel art
    int pixels[HEIGHT][WIDTH];

    // Initialize all pixels to black
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            pixels[i][j] = 0;
        }
    }

    // Generate some random shapes
    int shape_size = rand() % 10 + 1; // Randomly choose the size of the shape
    int shape_color = rand() % 7 + 1; // Randomly choose the color of the shape (1-7)
    for (int i = 0; i < 10; i++) {
        int x = rand() % WIDTH; // Randomly choose the x position of the shape
        int y = rand() % HEIGHT; // Randomly choose the y position of the shape
        for (int k = 0; k < shape_size; k++) {
            for (int l = 0; l < shape_size; l++) {
                if ((k - (shape_size / 2)) * (k - (shape_size / 2)) + (l - (shape_size / 2)) * (l - (shape_size / 2)) <= shape_size * shape_size / 4) {
                    pixels[y + k][x + l] = shape_color;
                }
            }
        }
    }

    // Print the pixel art
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (pixels[i][j] == 0) {
                printf("  ");
            } else {
                printf("%d ", pixels[i][j]);
            }
        }
        printf("\n");
    }

    return 0;
}