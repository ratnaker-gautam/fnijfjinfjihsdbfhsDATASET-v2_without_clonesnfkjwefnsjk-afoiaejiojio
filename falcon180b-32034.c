//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define HEIGHT 100
#define WIDTH 100

int main() {
    int image[HEIGHT][WIDTH]; // initialize the image array
    int i, j;

    for(i=0; i<HEIGHT; i++) {
        for(j=0; j<WIDTH; j++) {
            image[i][j] = rand() % 256; // fill the image with random values
        }
    }

    // display the original image
    printf("Original Image:\n");
    for(i=0; i<HEIGHT; i++) {
        for(j=0; j<WIDTH; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    // flip the image horizontally
    int flippedImage[HEIGHT][WIDTH];
    for(i=0; i<HEIGHT; i++) {
        for(j=0; j<WIDTH; j++) {
            flippedImage[i][j] = image[i][WIDTH-j-1];
        }
    }

    // display the flipped image
    printf("\nFlipped Image:\n");
    for(i=0; i<HEIGHT; i++) {
        for(j=0; j<WIDTH; j++) {
            printf("%d ", flippedImage[i][j]);
        }
        printf("\n");
    }

    // adjust brightness and contrast
    int brightness = 50;
    int contrast = 50;
    int adjustedImage[HEIGHT][WIDTH];
    for(i=0; i<HEIGHT; i++) {
        for(j=0; j<WIDTH; j++) {
            adjustedImage[i][j] = (image[i][j] + brightness) * (255 - contrast) / 255;
        }
    }

    // display the adjusted image
    printf("\nAdjusted Image:\n");
    for(i=0; i<HEIGHT; i++) {
        for(j=0; j<WIDTH; j++) {
            printf("%d ", adjustedImage[i][j]);
        }
        printf("\n");
    }

    return 0;
}