//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define HEIGHT 100
#define WIDTH 100

// Function to flip the image
void flipImage(int image[HEIGHT][WIDTH]) {
    int i, j;
    for(i = 0; i < HEIGHT; i++) {
        for(j = 0; j < WIDTH/2; j++) {
            int temp = image[i][j];
            image[i][j] = image[i][WIDTH-j-1];
            image[i][WIDTH-j-1] = temp;
        }
    }
}

// Function to change the brightness of the image
void changeBrightness(int image[HEIGHT][WIDTH], int brightness) {
    int i, j;
    for(i = 0; i < HEIGHT; i++) {
        for(j = 0; j < WIDTH; j++) {
            int value = image[i][j] + brightness;
            if(value > 255) {
                value = 255;
            } else if(value < 0) {
                value = 0;
            }
            image[i][j] = value;
        }
    }
}

// Function to change the contrast of the image
void changeContrast(int image[HEIGHT][WIDTH], int contrast) {
    int i, j;
    for(i = 0; i < HEIGHT; i++) {
        for(j = 0; j < WIDTH; j++) {
            int value = (image[i][j] * contrast) / 100;
            if(value > 255) {
                value = 255;
            } else if(value < 0) {
                value = 0;
            }
            image[i][j] = value;
        }
    }
}

int main() {
    int image[HEIGHT][WIDTH];

    // Initialize the image with random values
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            image[i][j] = rand() % 256;
        }
    }

    // Flip the image
    flipImage(image);

    // Change the brightness of the image
    int brightness = 50;
    changeBrightness(image, brightness);

    // Change the contrast of the image
    int contrast = 150;
    changeContrast(image, contrast);

    // Print the modified image
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    return 0;
}