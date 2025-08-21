//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 500
#define HEIGHT 500

int main() {

    // Initialize random seed
    srand(time(NULL));

    // Create image
    int image[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j] = rand() % 256; // Random value between 0 and 255
        }
    }

    // Flip image
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH/2; j++) {
            int temp = image[i][j];
            image[i][j] = image[i][WIDTH-1-j];
            image[i][WIDTH-1-j] = temp;
        }
    }

    // Change brightness
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int temp = image[i][j];
            temp = (temp * 2) - 255; // Double the value and subtract 255
            image[i][j] = temp;
        }
    }

    // Change contrast
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int temp = image[i][j];
            temp = (temp - 128) * 2; // Subtract 128 and double the value
            image[i][j] = temp;
        }
    }

    // Print image
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    return 0;
}