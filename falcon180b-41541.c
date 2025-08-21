//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define HEIGHT 100
#define WIDTH 100
#define MAX_VALUE 255

int main() {
    int image[HEIGHT][WIDTH];
    int new_image[HEIGHT][WIDTH];
    int i, j;

    // Initialize the image
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            image[i][j] = (i * WIDTH + j) % MAX_VALUE;
        }
    }

    // Flip the image
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            new_image[i][j] = image[HEIGHT - i - 1][WIDTH - j - 1];
        }
    }

    // Change brightness and contrast
    int brightness = 50;
    int contrast = 50;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            int value = new_image[i][j];
            value = ((value * contrast) / 100) + brightness;
            if (value > MAX_VALUE) {
                value = MAX_VALUE;
            } else if (value < 0) {
                value = 0;
            }
            new_image[i][j] = value;
        }
    }

    // Print the new image
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%d ", new_image[i][j]);
        }
        printf("\n");
    }

    return 0;
}