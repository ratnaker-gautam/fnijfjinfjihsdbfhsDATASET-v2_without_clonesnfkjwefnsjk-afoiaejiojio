//Falcon-180B DATASET v1.0 Category: Image Editor ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 500
#define HEIGHT 500

int main() {
    srand(time(NULL));

    // Initialize image
    int image[HEIGHT][WIDTH] = {0};

    // Fill image with random values
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j] = rand() % 256;
        }
    }

    // Display original image
    printf("Original Image:\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    // Apply grayscale filter
    int grayImage[HEIGHT][WIDTH] = {0};
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int r = (image[i][j] >> 16) & 0xFF;
            int g = (image[i][j] >> 8) & 0xFF;
            int b = image[i][j] & 0xFF;
            int avg = (r + g + b) / 3;
            grayImage[i][j] = avg;
        }
    }

    // Display grayscale image
    printf("\nGrayscale Image:\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", grayImage[i][j]);
        }
        printf("\n");
    }

    // Apply blur filter
    int blurImage[HEIGHT][WIDTH] = {0};
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int sum = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    sum += grayImage[(i + k) % HEIGHT][(j + l) % WIDTH];
                }
            }
            blurImage[i][j] = sum / 9;
        }
    }

    // Display blurred image
    printf("\nBlurred Image:\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", blurImage[i][j]);
        }
        printf("\n");
    }

    return 0;
}