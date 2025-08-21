//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define HEIGHT 100
#define WIDTH 100

int main() {
    int image[HEIGHT][WIDTH];
    int new_image[HEIGHT][WIDTH];
    int x, y;

    // Initialize the image with random values
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            image[y][x] = rand() % 256;
        }
    }

    // Flip the image horizontally
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH / 2; x++) {
            new_image[y][x] = image[y][WIDTH - x - 1];
            new_image[y][WIDTH - x - 1] = image[y][x];
        }
    }

    // Change the brightness and contrast of the image
    int brightness = 50;
    int contrast = 150;

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            int value = (image[y][x] + brightness) * contrast / 255;
            new_image[y][x] = value > 255? 255 : value < 0? 0 : value;
        }
    }

    // Print the original and modified images
    printf("Original image:\n");
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            printf("%d ", image[y][x]);
        }
        printf("\n");
    }

    printf("\nModified image:\n");
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            printf("%d ", new_image[y][x]);
        }
        printf("\n");
    }

    return 0;
}