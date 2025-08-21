//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <ctype.h>
#include <string.h>
#include <limits.h>
#include <stdbool.h>

#define HEIGHT 200
#define WIDTH 200

int main() {
    int image[HEIGHT][WIDTH];
    int flipped[HEIGHT][WIDTH];

    // Initialize image with random values
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j] = rand() % 256;
        }
    }

    // Flip image horizontally
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            flipped[i][j] = image[i][WIDTH - j - 1];
        }
    }

    // Change brightness
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int new_value = image[i][j] + 50;
            if (new_value > 255) {
                new_value = 255;
            }
            flipped[i][j] = new_value;
        }
    }

    // Change contrast
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int new_value = flipped[i][j] * 2;
            if (new_value > 255) {
                new_value = 255;
            }
            flipped[i][j] = new_value;
        }
    }

    // Print original and modified images
    printf("Original image:\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    printf("\nModified image:\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", flipped[i][j]);
        }
        printf("\n");
    }

    return 0;
}