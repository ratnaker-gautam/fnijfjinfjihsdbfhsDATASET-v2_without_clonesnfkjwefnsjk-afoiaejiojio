//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to flip an image
void flipImage(int image[100][100], int rows, int cols) {
    for(int i=0; i<rows; i++) {
        for(int j=0; j<cols/2; j++) {
            int temp = image[i][j];
            image[i][j] = image[i][cols-j-1];
            image[i][cols-j-1] = temp;
        }
    }
}

// Function to change brightness/contrast of an image
void changeBrightness(int image[100][100], int rows, int cols, float brightness) {
    for(int i=0; i<rows; i++) {
        for(int j=0; j<cols; j++) {
            int temp = (int) (image[i][j] * brightness);
            image[i][j] = temp;
        }
    }
}

int main() {
    int image[100][100];

    // Initialize the image
    for(int i=0; i<100; i++) {
        for(int j=0; j<100; j++) {
            image[i][j] = rand() % 256;
        }
    }

    // Flip the image
    flipImage(image, 100, 100);

    // Print the flipped image
    for(int i=0; i<100; i++) {
        for(int j=0; j<100; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    // Change the brightness/contrast of the image
    changeBrightness(image, 100, 100, 1.5);

    // Print the changed image
    for(int i=0; i<100; i++) {
        for(int j=0; j<100; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    return 0;
}