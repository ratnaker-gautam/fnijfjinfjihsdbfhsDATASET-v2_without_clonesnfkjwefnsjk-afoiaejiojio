//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <string.h>

#define HEIGHT 100
#define WIDTH 100

int main() {
    srand(time(NULL));
    int img[HEIGHT][WIDTH]; // Initialize the image array
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            img[i][j] = rand() % 256; // Fill the image with random pixel values
        }
    }

    // Display the original image
    printf("Original Image:\n");
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%d ", img[i][j]);
        }
        printf("\n");
    }

    // Flip the image horizontally
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH / 2; j++) {
            int temp = img[i][j];
            img[i][j] = img[i][WIDTH - j - 1];
            img[i][WIDTH - j - 1] = temp;
        }
    }

    // Display the flipped image
    printf("\nFlipped Image:\n");
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%d ", img[i][j]);
        }
        printf("\n");
    }

    // Change brightness/contrast of the image
    int brightness = 50; // Increase or decrease the brightness
    int contrast = 50; // Increase or decrease the contrast

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            int value = (img[i][j] * (100 + contrast)) / 100 + brightness;
            if (value > 255) {
                value = 255;
            } else if (value < 0) {
                value = 0;
            }
            img[i][j] = value;
        }
    }

    // Display the modified image
    printf("\nModified Image:\n");
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%d ", img[i][j]);
        }
        printf("\n");
    }

    return 0;
}