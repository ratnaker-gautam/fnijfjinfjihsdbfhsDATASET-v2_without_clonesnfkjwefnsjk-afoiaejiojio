//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define HEIGHT 100
#define WIDTH 100

// Function to flip the image horizontally
void flipHorizontally(int image[HEIGHT][WIDTH]) {
    int i, j;
    for(i=0; i<HEIGHT; i++) {
        for(j=0; j<WIDTH/2; j++) {
            int temp = image[i][j];
            image[i][j] = image[i][WIDTH-j-1];
            image[i][WIDTH-j-1] = temp;
        }
    }
}

// Function to adjust brightness and contrast of the image
void adjustBrightnessContrast(int image[HEIGHT][WIDTH], float brightnessFactor, float contrastFactor) {
    int i, j;
    for(i=0; i<HEIGHT; i++) {
        for(j=0; j<WIDTH; j++) {
            int value = image[i][j];
            value = (int)((value * brightnessFactor) + 128);
            value = (int)((value - 128) * contrastFactor) + 128;
            image[i][j] = value;
        }
    }
}

// Function to display the image
void displayImage(int image[HEIGHT][WIDTH]) {
    int i, j;
    for(i=0; i<HEIGHT; i++) {
        for(j=0; j<WIDTH; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int image[HEIGHT][WIDTH];

    // Initialize the image with some values
    for(int i=0; i<HEIGHT; i++) {
        for(int j=0; j<WIDTH; j++) {
            image[i][j] = i*j;
        }
    }

    // Display the original image
    printf("Original Image:\n");
    displayImage(image);

    // Flip the image horizontally
    flipHorizontally(image);

    // Display the flipped image
    printf("Flipped Image:\n");
    displayImage(image);

    // Adjust brightness and contrast of the image
    float brightnessFactor = 1.5;
    float contrastFactor = 2.0;
    adjustBrightnessContrast(image, brightnessFactor, contrastFactor);

    // Display the adjusted image
    printf("Adjusted Image:\n");
    displayImage(image);

    return 0;
}