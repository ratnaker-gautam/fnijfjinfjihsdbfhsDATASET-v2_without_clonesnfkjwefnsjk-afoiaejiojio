//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 256
#define HEIGHT 256

int main() {
    int image[WIDTH][HEIGHT];
    int flipped_image[WIDTH][HEIGHT];
    int brightness = 100;
    int contrast = 50;

    // Generate random image
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            image[i][j] = rand() % 256;
        }
    }

    // Flip image
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            flipped_image[i][j] = image[WIDTH - i - 1][j];
        }
    }

    // Adjust brightness and contrast
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            int new_value = ((image[i][j] * brightness) / 100) + contrast;
            flipped_image[i][j] = new_value > 255? 255 : new_value;
        }
    }

    // Print original and flipped image
    printf("Original image:\n");
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    printf("\nFlipped image with adjusted brightness and contrast:\n");
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%d ", flipped_image[i][j]);
        }
        printf("\n");
    }

    return 0;
}