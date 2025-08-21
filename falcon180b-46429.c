//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define ROWS 100
#define COLS 100

// Function to flip the image
void flipImage(int image[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS / 2; j++) {
            int temp = image[i][j];
            image[i][j] = image[i][COLS - j - 1];
            image[i][COLS - j - 1] = temp;
        }
    }
}

// Function to change brightness and contrast
void changeBrightnessAndContrast(int image[ROWS][COLS], int brightness, int contrast) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            int value = image[i][j];
            int newValue = ((brightness * value) / 100) + ((contrast * (255 - value)) / 100);
            if (newValue > 255) {
                newValue = 255;
            } else if (newValue < 0) {
                newValue = 0;
            }
            image[i][j] = newValue;
        }
    }
}

int main() {
    srand(time(NULL));

    // Initialize the image with random values
    int image[ROWS][COLS];
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            image[i][j] = rand() % 256;
        }
    }

    // Print the original image
    printf("Original Image:\n");
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    // Flip the image
    flipImage(image);
    printf("\nFlipped Image:\n");
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    // Change brightness and contrast
    int brightness = 150;
    int contrast = 50;
    changeBrightnessAndContrast(image, brightness, contrast);
    printf("\nBrightness and Contrast Adjusted Image:\n");
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    return 0;
}