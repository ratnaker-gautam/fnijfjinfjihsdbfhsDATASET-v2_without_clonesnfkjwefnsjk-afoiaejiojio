//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define HEIGHT 100
#define WIDTH 100

int main() {
    int image[HEIGHT][WIDTH]; // declare 2D array to store image pixels
    int flipped_image[HEIGHT][WIDTH]; // declare 2D array to store flipped image pixels
    int temp_image[HEIGHT][WIDTH]; // declare 2D array to store temporary image during flipping

    // initialize image with random values
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j] = rand() % 256; // generate random pixel value between 0 and 255
        }
    }

    // print original image
    printf("Original Image:\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    // flip image horizontally
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            temp_image[i][j] = image[i][WIDTH - j - 1]; // copy pixel from original image to temporary image in reverse order
        }
    }

    // copy temporary image to flipped image
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            flipped_image[i][j] = temp_image[i][j];
        }
    }

    // print flipped image
    printf("\nFlipped Image:\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", flipped_image[i][j]);
        }
        printf("\n");
    }

    // change brightness and contrast of original image
    int brightness = 50;
    int contrast = 20;
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int new_pixel_value = (image[i][j] + brightness) * (contrast + 100) / 100; // apply brightness and contrast adjustments
            image[i][j] = new_pixel_value;
        }
    }

    // print adjusted image
    printf("\nAdjusted Image:\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    return 0;
}