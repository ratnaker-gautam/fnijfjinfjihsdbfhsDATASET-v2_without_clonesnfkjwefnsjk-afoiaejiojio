//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000 // maximum size of image
#define WATERMARK_SIZE 10 // size of watermark

void add_watermark(int *image, int watermark) {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            if (image[i * MAX_SIZE + j] == 0) {
                image[i * MAX_SIZE + j] = watermark;
            }
        }
    }
}

void display_image(int *image) {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            printf("%d ", image[i * MAX_SIZE + j]);
        }
        printf("\n");
    }
}

int main() {
    int image[MAX_SIZE * MAX_SIZE]; // image array
    int watermark = 42; // watermark value
    int i, j;

    // initialize image array with random values
    for (i = 0; i < MAX_SIZE * MAX_SIZE; i++) {
        image[i] = rand() % 256;
    }

    // add watermark to image
    add_watermark(image, watermark);

    // display original image
    printf("Original image:\n");
    display_image(image);

    // display watermarked image
    printf("Watermarked image:\n");
    display_image(image);

    return 0;
}