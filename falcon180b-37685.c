//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define IMAGE_WIDTH 512
#define IMAGE_HEIGHT 512
#define WATERMARK_WIDTH 64
#define WATERMARK_HEIGHT 64
#define MAX_VALUE 255

int main() {
    int i, j, k, l;
    int watermark[WATERMARK_WIDTH][WATERMARK_HEIGHT];
    int image[IMAGE_WIDTH][IMAGE_HEIGHT];
    int watermark_image[IMAGE_WIDTH][IMAGE_HEIGHT];
    double alpha = 0.5;
    double beta = 0.5;
    double gamma = 0.5;
    double delta = 0.5;
    double epsilon = 0.5;
    double zeta = 0.5;

    srand(time(NULL));

    // Generate a random watermark
    for (i = 0; i < WATERMARK_WIDTH; i++) {
        for (j = 0; j < WATERMARK_HEIGHT; j++) {
            watermark[i][j] = rand() % MAX_VALUE;
        }
    }

    // Generate a random image
    for (i = 0; i < IMAGE_WIDTH; i++) {
        for (j = 0; j < IMAGE_HEIGHT; j++) {
            image[i][j] = rand() % MAX_VALUE;
        }
    }

    // Apply the watermark to the image
    for (i = 0; i < IMAGE_WIDTH; i++) {
        for (j = 0; j < IMAGE_HEIGHT; j++) {
            int sum = 0;
            for (k = 0; k < WATERMARK_WIDTH; k++) {
                for (l = 0; l < WATERMARK_HEIGHT; l++) {
                    int x = i + k - WATERMARK_WIDTH / 2;
                    int y = j + l - WATERMARK_HEIGHT / 2;
                    if (x >= 0 && x < IMAGE_WIDTH && y >= 0 && y < IMAGE_HEIGHT) {
                        sum += alpha * watermark[k][l] * image[x][y];
                    }
                }
            }
            watermark_image[i][j] = sum;
        }
    }

    // Print the watermarked image
    for (i = 0; i < IMAGE_WIDTH; i++) {
        for (j = 0; j < IMAGE_HEIGHT; j++) {
            printf("%d ", watermark_image[i][j]);
        }
        printf("\n");
    }

    return 0;
}