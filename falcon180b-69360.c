//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 512
#define HEIGHT 512

int main() {
    // Initialize image
    int image[WIDTH][HEIGHT];
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            image[i][j] = rand() % 256;
        }
    }

    // Flip image
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT / 2; j++) {
            int temp = image[i][j];
            image[i][j] = image[i][HEIGHT - 1 - j];
            image[i][HEIGHT - 1 - j] = temp;
        }
    }

    // Change brightness
    int factor = 2;
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            image[i][j] *= factor;
        }
    }

    // Change contrast
    factor = 3;
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            image[i][j] += factor;
        }
    }

    // Save image
    FILE *fp = fopen("image.raw", "wb");
    if (fp == NULL) {
        printf("Error: Could not save image.\n");
        return 1;
    }
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            fprintf(fp, "%d ", image[i][j]);
        }
    }
    fclose(fp);

    printf("Image saved as image.raw.\n");
    return 0;
}