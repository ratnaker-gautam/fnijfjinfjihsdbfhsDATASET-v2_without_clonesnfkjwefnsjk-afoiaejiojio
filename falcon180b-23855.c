//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define HEIGHT 100
#define WIDTH 100

// Function to flip the image
void flipImage(int image[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH/2; j++) {
            int temp = image[i][j];
            image[i][j] = image[i][WIDTH-j-1];
            image[i][WIDTH-j-1] = temp;
        }
    }
}

// Function to change brightness
void changeBrightness(int image[HEIGHT][WIDTH], int factor) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int temp = image[i][j] + factor;
            if (temp > 255) {
                temp = 255;
            } else if (temp < 0) {
                temp = 0;
            }
            image[i][j] = temp;
        }
    }
}

// Function to change contrast
void changeContrast(int image[HEIGHT][WIDTH], int factor) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int temp = image[i][j] * factor;
            if (temp > 255) {
                temp = 255;
            } else if (temp < 0) {
                temp = 0;
            }
            image[i][j] = temp;
        }
    }
}

// Function to display the image
void displayImage(int image[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Initialize the image with random values
    int image[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j] = rand() % 256;
        }
    }

    // Display the original image
    printf("Original Image:\n");
    displayImage(image);

    // Flip the image
    flipImage(image);
    printf("Flipped Image:\n");
    displayImage(image);

    // Change brightness
    int brightnessFactor = 50;
    changeBrightness(image, brightnessFactor);
    printf("Brightness Increased Image:\n");
    displayImage(image);

    // Change contrast
    int contrastFactor = 2;
    changeContrast(image, contrastFactor);
    printf("Contrast Increased Image:\n");
    displayImage(image);

    return 0;
}