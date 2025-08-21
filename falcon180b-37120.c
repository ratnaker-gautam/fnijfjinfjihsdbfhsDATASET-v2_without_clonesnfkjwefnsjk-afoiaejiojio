//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 100
#define HEIGHT 100
#define MAX_VALUE 255

// Function declarations
void flipImage(int image[HEIGHT][WIDTH]);
void changeBrightness(int image[HEIGHT][WIDTH], int value);
void changeContrast(int image[HEIGHT][WIDTH], int value);

int main() {
    int image[HEIGHT][WIDTH];

    // Initialize image with random values
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j] = rand() % MAX_VALUE;
        }
    }

    // Flip the image
    flipImage(image);

    // Change brightness
    changeBrightness(image, 50);

    // Change contrast
    changeContrast(image, 2);

    // Print the final image
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    return 0;
}

// Function to flip the image horizontally
void flipImage(int image[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH / 2; j++) {
            int temp = image[i][j];
            image[i][j] = image[i][WIDTH - j - 1];
            image[i][WIDTH - j - 1] = temp;
        }
    }
}

// Function to change the brightness of the image
void changeBrightness(int image[HEIGHT][WIDTH], int value) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j] += value;
            if (image[i][j] > MAX_VALUE) {
                image[i][j] = MAX_VALUE;
            } else if (image[i][j] < 0) {
                image[i][j] = 0;
            }
        }
    }
}

// Function to change the contrast of the image
void changeContrast(int image[HEIGHT][WIDTH], int value) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j] = (image[i][j] * value) / MAX_VALUE;
        }
    }
}