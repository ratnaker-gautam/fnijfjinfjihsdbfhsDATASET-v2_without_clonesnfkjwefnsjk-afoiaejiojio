//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 200
#define HEIGHT 200
#define MAX_VALUE 255

// Function prototypes
void flipImage(int image[HEIGHT][WIDTH]);
void changeBrightness(int image[HEIGHT][WIDTH], int delta);
void changeContrast(int image[HEIGHT][WIDTH], int delta);

int main() {
    // Initialize the image with random values
    int image[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j] = rand() % MAX_VALUE;
        }
    }

    // Flip the image
    flipImage(image);

    // Change the brightness
    changeBrightness(image, 50);

    // Change the contrast
    changeContrast(image, 25);

    // Print the modified image
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    return 0;
}

void flipImage(int image[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH / 2; j++) {
            int temp = image[i][j];
            image[i][j] = image[i][WIDTH - j - 1];
            image[i][WIDTH - j - 1] = temp;
        }
    }
}

void changeBrightness(int image[HEIGHT][WIDTH], int delta) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int value = image[i][j] + delta;
            if (value > MAX_VALUE) {
                value = MAX_VALUE;
            } else if (value < 0) {
                value = 0;
            }
            image[i][j] = value;
        }
    }
}

void changeContrast(int image[HEIGHT][WIDTH], int delta) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int value = (image[i][j] * (MAX_VALUE - delta)) / MAX_VALUE;
            if (value > MAX_VALUE) {
                value = MAX_VALUE;
            } else if (value < 0) {
                value = 0;
            }
            image[i][j] = value;
        }
    }
}