//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 100
#define HEIGHT 100

int main() {
    int image[WIDTH][HEIGHT] = {0}; // Initialize the image with zeros
    int flipped_image[WIDTH][HEIGHT] = {0}; // Initialize the flipped image with zeros

    // Fill the image with random values
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            image[i][j] = rand() % 256; // Generate a random value between 0 and 255
        }
    }

    // Flip the image horizontally
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            flipped_image[i][HEIGHT-j-1] = image[i][j]; // Flip the image horizontally
        }
    }

    // Change the brightness and contrast of the image
    int brightness = 50; // Increase or decrease the brightness
    int contrast = 50; // Increase or decrease the contrast

    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            flipped_image[i][j] = (int) ((image[i][j] * (1 + contrast / 100.0)) + brightness); // Apply the brightness and contrast changes
        }
    }

    // Print the original image
    printf("Original Image:\n");
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    // Print the flipped image
    printf("\nFlipped Image:\n");
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%d ", flipped_image[i][j]);
        }
        printf("\n");
    }

    return 0;
}