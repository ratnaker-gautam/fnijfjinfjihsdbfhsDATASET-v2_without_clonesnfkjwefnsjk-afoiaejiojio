//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 100
#define HEIGHT 100

// Function to flip an image horizontally
void flip_horizontal(int image[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH / 2; j++) {
            int temp = image[i][j];
            image[i][j] = image[i][WIDTH - j - 1];
            image[i][WIDTH - j - 1] = temp;
        }
    }
}

// Function to adjust the brightness of an image
void adjust_brightness(int image[HEIGHT][WIDTH], float factor) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int value = (int) (image[i][j] * factor);
            if (value < 0)
                value = 0;
            else if (value > 255)
                value = 255;
            image[i][j] = value;
        }
    }
}

// Function to adjust the contrast of an image
void adjust_contrast(int image[HEIGHT][WIDTH], float factor) {
    int max_value = 0;
    int min_value = 255;

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (image[i][j] < min_value)
                min_value = image[i][j];
            else if (image[i][j] > max_value)
                max_value = image[i][j];
        }
    }

    float range = max_value - min_value;
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int value = (int) (((image[i][j] - min_value) / range) * factor * range) + min_value;
            if (value < 0)
                value = 0;
            else if (value > 255)
                value = 255;
            image[i][j] = value;
        }
    }
}

int main() {
    int image[HEIGHT][WIDTH];

    // Initialize the image with random values
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j] = rand() % 256;
        }
    }

    // Flip the image horizontally
    flip_horizontal(image);

    // Adjust the brightness by a factor of 1.5
    adjust_brightness(image, 1.5);

    // Adjust the contrast by a factor of 2
    adjust_contrast(image, 2);

    // Print the original and modified images side by side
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
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    return 0;
}