//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define HEIGHT 100
#define WIDTH 100

// Function to flip an image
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

// Function to change brightness of an image
void changeBrightness(int image[HEIGHT][WIDTH], float factor) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            image[i][j] = round(image[i][j] * factor);
        }
    }
}

// Function to change contrast of an image
void changeContrast(int image[HEIGHT][WIDTH], float factor) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            image[i][j] = round((image[i][j] - 127) * factor + 127);
        }
    }
}

int main() {
    int image[HEIGHT][WIDTH];

    // Initialize the image with some values
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j] = i * WIDTH + j;
        }
    }

    // Flip the image
    flipImage(image);

    // Change brightness of the image
    changeBrightness(image, 1.5);

    // Change contrast of the image
    changeContrast(image, 2.0);

    // Print the modified image
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    return 0;
}