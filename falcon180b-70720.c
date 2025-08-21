//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define HEIGHT 100
#define WIDTH 100

// Function to flip an image
void flipImage(int image[HEIGHT][WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH/2; j++) {
            int temp = image[i][j];
            image[i][j] = image[i][WIDTH-j-1];
            image[i][WIDTH-j-1] = temp;
        }
    }
}

// Function to change brightness
void changeBrightness(int image[HEIGHT][WIDTH], int factor) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            int value = image[i][j] + (255 - image[i][j]) * factor / 2;
            image[i][j] = value > 255? 255 : value;
        }
    }
}

// Function to change contrast
void changeContrast(int image[HEIGHT][WIDTH], int factor) {
    int i, j;
    int mean = 0;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            mean += image[i][j];
        }
    }
    mean /= HEIGHT * WIDTH;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            int value = (image[i][j] - mean) * factor + mean;
            image[i][j] = value > 255? 255 : value;
        }
    }
}

int main() {
    int image[HEIGHT][WIDTH];
    // Initialize the image with some values
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j] = rand() % 256;
        }
    }

    // Flip the image
    flipImage(image);

    // Change brightness
    changeBrightness(image, 150);

    // Change contrast
    changeContrast(image, 200);

    // Print the modified image
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    return 0;
}