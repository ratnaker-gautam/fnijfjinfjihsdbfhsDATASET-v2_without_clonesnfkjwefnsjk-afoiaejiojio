//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define HEIGHT 100
#define WIDTH 100

// Function to flip the image
void flipImage(int image[HEIGHT][WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH / 2; j++) {
            int temp = image[i][j];
            image[i][j] = image[i][WIDTH - j - 1];
            image[i][WIDTH - j - 1] = temp;
        }
    }
}

// Function to change brightness and contrast
void changeBrightnessContrast(int image[HEIGHT][WIDTH], int brightness, int contrast) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            int value = image[i][j];
            value += brightness;
            value *= contrast;
            image[i][j] = value;
        }
    }
}

// Function to display the image
void displayImage(int image[HEIGHT][WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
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

    // Flip the image
    flipImage(image);

    // Change brightness and contrast
    changeBrightnessContrast(image, 50, 1.5);

    // Display the image
    printf("Original Image:\n");
    displayImage(image);

    return 0;
}