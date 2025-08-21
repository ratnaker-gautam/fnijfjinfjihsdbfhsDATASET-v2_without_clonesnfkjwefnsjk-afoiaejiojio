//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define HEIGHT 100
#define WIDTH 100
#define MAX_VALUE 255

int main() {
    unsigned char image[HEIGHT][WIDTH]; // Initialize the image array
    int i, j;

    // Fill the image with random pixel values
    for(i = 0; i < HEIGHT; i++) {
        for(j = 0; j < WIDTH; j++) {
            image[i][j] = rand() % MAX_VALUE;
        }
    }

    // Print the original image
    printf("Original Image:\n");
    for(i = 0; i < HEIGHT; i++) {
        for(j = 0; j < WIDTH; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    // Flip the image horizontally
    unsigned char flipped_image[HEIGHT][WIDTH];
    for(i = 0; i < HEIGHT; i++) {
        for(j = 0; j < WIDTH; j++) {
            flipped_image[i][WIDTH - j - 1] = image[i][j];
        }
    }

    // Print the flipped image
    printf("\nFlipped Image:\n");
    for(i = 0; i < HEIGHT; i++) {
        for(j = 0; j < WIDTH; j++) {
            printf("%d ", flipped_image[i][j]);
        }
        printf("\n");
    }

    // Change the brightness of the image
    int brightness = 50;
    for(i = 0; i < HEIGHT; i++) {
        for(j = 0; j < WIDTH; j++) {
            int new_value = (image[i][j] + brightness) % MAX_VALUE;
            if(new_value < 0) {
                new_value += MAX_VALUE;
            }
            image[i][j] = new_value;
        }
    }

    // Print the brightened image
    printf("\nBrightened Image:\n");
    for(i = 0; i < HEIGHT; i++) {
        for(j = 0; j < WIDTH; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    // Change the contrast of the image
    int contrast = 50;
    for(i = 0; i < HEIGHT; i++) {
        for(j = 0; j < WIDTH; j++) {
            int new_value = ((image[i][j] * (MAX_VALUE - contrast)) / MAX_VALUE) + contrast;
            image[i][j] = new_value;
        }
    }

    // Print the contrasted image
    printf("\nContrasted Image:\n");
    for(i = 0; i < HEIGHT; i++) {
        for(j = 0; j < WIDTH; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    return 0;
}