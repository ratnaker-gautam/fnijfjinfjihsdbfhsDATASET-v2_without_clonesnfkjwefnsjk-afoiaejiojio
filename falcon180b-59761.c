//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define HEIGHT 300
#define WIDTH 400

// Function prototypes
void flipImage(int image[HEIGHT][WIDTH]);
void changeBrightness(int image[HEIGHT][WIDTH], int value);
void changeContrast(int image[HEIGHT][WIDTH], int value);

int main() {
    int image[HEIGHT][WIDTH];

    // Initialize image
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j] = rand() % 256; // Generate random pixel values
        }
    }

    // Flip image
    flipImage(image);

    // Change brightness
    changeBrightness(image, 50);

    // Change contrast
    changeContrast(image, 200);

    // Print image
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    return 0;
}

// Flip image horizontally
void flipImage(int image[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH / 2; j++) {
            int temp = image[i][j];
            image[i][j] = image[i][WIDTH - j - 1];
            image[i][WIDTH - j - 1] = temp;
        }
    }
}

// Change brightness of image
void changeBrightness(int image[HEIGHT][WIDTH], int value) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j] += value;
            if (image[i][j] > 255) {
                image[i][j] = 255;
            } else if (image[i][j] < 0) {
                image[i][j] = 0;
            }
        }
    }
}

// Change contrast of image
void changeContrast(int image[HEIGHT][WIDTH], int value) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j] = (image[i][j] * value) / 256;
            if (image[i][j] > 255) {
                image[i][j] = 255;
            } else if (image[i][j] < 0) {
                image[i][j] = 0;
            }
        }
    }
}