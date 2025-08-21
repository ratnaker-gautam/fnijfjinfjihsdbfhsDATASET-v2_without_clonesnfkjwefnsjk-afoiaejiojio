//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>

#define WATERMARK_SIZE 10
#define IMAGE_SIZE 100
#define NUM_WATERMARKS 5

void add_watermark(int watermark[], int image[][IMAGE_SIZE], int num_watermarks) {
    for (int i = 0; i < num_watermarks; i++) {
        for (int j = 0; j < WATERMARK_SIZE; j++) {
            for (int k = 0; k < WATERMARK_SIZE; k++) {
                if (watermark[i] == 1) {
                    image[i][j * IMAGE_SIZE + k] = 255;
                } else {
                    image[i][j * IMAGE_SIZE + k] = 0;
                }
            }
        }
    }
}

int main() {
    int watermark[NUM_WATERMARKS];
    int image[NUM_WATERMARKS][IMAGE_SIZE];

    for (int i = 0; i < NUM_WATERMARKS; i++) {
        watermark[i] = rand() % 2;
        for (int j = 0; j < IMAGE_SIZE; j++) {
            for (int k = 0; k < IMAGE_SIZE; k++) {
                image[i][j * IMAGE_SIZE + k] = rand() % 256;
            }
        }
    }

    add_watermark(watermark, image, NUM_WATERMARKS);

    for (int i = 0; i < NUM_WATERMARKS; i++) {
        for (int j = 0; j < IMAGE_SIZE; j++) {
            for (int k = 0; k < IMAGE_SIZE; k++) {
                printf("%d ", image[i][j * IMAGE_SIZE + k]);
            }
            printf("\n");
        }
        printf("\n");
    }

    return 0;
}