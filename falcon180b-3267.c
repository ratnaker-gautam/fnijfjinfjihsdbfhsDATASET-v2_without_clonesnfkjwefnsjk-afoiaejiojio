//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define HEIGHT 100
#define WIDTH 100
#define MAX_VALUE 255

// Function to flip the image horizontally
void flipHorizontal(int image[HEIGHT][WIDTH]) {
    for(int i=0; i<HEIGHT; i++) {
        for(int j=0; j<WIDTH/2; j++) {
            int temp = image[i][j];
            image[i][j] = image[i][WIDTH-1-j];
            image[i][WIDTH-1-j] = temp;
        }
    }
}

// Function to flip the image vertically
void flipVertical(int image[HEIGHT][WIDTH]) {
    for(int i=0; i<HEIGHT/2; i++) {
        for(int j=0; j<WIDTH; j++) {
            int temp = image[i][j];
            image[i][j] = image[HEIGHT-1-i][j];
            image[HEIGHT-1-i][j] = temp;
        }
    }
}

// Function to adjust brightness of the image
void adjustBrightness(int image[HEIGHT][WIDTH], int factor) {
    for(int i=0; i<HEIGHT; i++) {
        for(int j=0; j<WIDTH; j++) {
            int value = image[i][j] + factor;
            if(value > MAX_VALUE) {
                value = MAX_VALUE;
            } else if(value < 0) {
                value = 0;
            }
            image[i][j] = value;
        }
    }
}

// Function to adjust contrast of the image
void adjustContrast(int image[HEIGHT][WIDTH], int factor) {
    for(int i=0; i<HEIGHT; i++) {
        for(int j=0; j<WIDTH; j++) {
            int value = image[i][j];
            value = (value * factor) / 100;
            if(value > MAX_VALUE) {
                value = MAX_VALUE;
            } else if(value < 0) {
                value = 0;
            }
            image[i][j] = value;
        }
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

    // Flip the image horizontally
    flipHorizontal(image);

    // Flip the image vertically
    flipVertical(image);

    // Adjust brightness of the image
    adjustBrightness(image, 50);

    // Adjust contrast of the image
    adjustContrast(image, 150);

    // Print the final image
    for(int i=0; i<HEIGHT; i++) {
        for(int j=0; j<WIDTH; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    return 0;
}