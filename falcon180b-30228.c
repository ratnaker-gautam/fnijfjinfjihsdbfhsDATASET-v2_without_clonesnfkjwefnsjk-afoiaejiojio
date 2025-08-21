//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define HEIGHT 100
#define WIDTH 100

int main() {
    int image[HEIGHT][WIDTH]; // 2D array to hold image pixels
    int flipped_image[HEIGHT][WIDTH]; // 2D array to hold flipped image pixels
    int i, j;

    // Initialize image with random values
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            image[i][j] = rand() % 256; // Random value between 0 and 255
        }
    }

    // Flip image horizontally
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            flipped_image[i][j] = image[i][WIDTH - j - 1]; // Flip horizontally
        }
    }

    // Change brightness and contrast
    int brightness = 50; // Increase brightness by 50
    int contrast = 25; // Increase contrast by 25
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            int value = (image[i][j] + brightness) * (contrast + 100) / 100;
            flipped_image[i][j] = value;
        }
    }

    // Print original and flipped images
    printf("Original Image:\n");
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    printf("\nFlipped Image:\n");
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%d ", flipped_image[i][j]);
        }
        printf("\n");
    }

    return 0;
}