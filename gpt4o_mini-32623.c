//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 8
#define HEIGHT 8
#define WATERMARK_HEIGHT 2
#define WATERMARK_WIDTH 2

void printImage(int image[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }
}

void printWatermark(int watermark[WATERMARK_HEIGHT][WATERMARK_WIDTH]) {
    for (int i = 0; i < WATERMARK_HEIGHT; i++) {
        for (int j = 0; j < WATERMARK_WIDTH; j++) {
            printf("%d ", watermark[i][j]);
        }
        printf("\n");
    }
}

void embedWatermark(int image[HEIGHT][WIDTH], int watermark[WATERMARK_HEIGHT][WATERMARK_WIDTH], int positionX, int positionY) {
    for (int i = 0; i < WATERMARK_HEIGHT; i++) {
        for (int j = 0; j < WATERMARK_WIDTH; j++) {
            if (positionX + i < HEIGHT && positionY + j < WIDTH) {
                image[positionX + i][positionY + j] |= watermark[i][j]; // Bitwise OR for embedding
            }
        }
    }
}

void extractWatermark(int image[HEIGHT][WIDTH], int watermark[WATERMARK_HEIGHT][WATERMARK_WIDTH], int positionX, int positionY) {
    for (int i = 0; i < WATERMARK_HEIGHT; i++) {
        for (int j = 0; j < WATERMARK_WIDTH; j++) {
            if (positionX + i < HEIGHT && positionY + j < WIDTH) {
                watermark[i][j] = image[positionX + i][positionY + j] & 1; // Extract the LSB for watermark
            }
        }
    }
}

int main() {
    // Create a simple image (a block of pixels)
    int image[HEIGHT][WIDTH] = {
        {0, 0, 0, 0, 1, 1, 1, 1},
        {0, 0, 0, 0, 1, 1, 1, 1},
        {0, 0, 0, 0, 1, 1, 1, 1},
        {0, 0, 0, 0, 1, 1, 1, 1},
        {0, 0, 0, 0, 1, 1, 1, 1},
        {0, 0, 0, 0, 1, 1, 1, 1},
        {0, 0, 0, 0, 1, 1, 1, 1},
        {0, 0, 0, 0, 1, 1, 1, 1}
    };

    // Create a simple watermark (2x2)
    int watermark[WATERMARK_HEIGHT][WATERMARK_WIDTH] = {
        {1, 0},
        {0, 1}
    };

    printf("Original Image:\n");
    printImage(image);

    // Embed the watermark into the image
    embedWatermark(image, watermark, 4, 4);
    printf("\nImage after embedding watermark:\n");
    printImage(image);

    // Prepare to extract the watermark
    int extractedWatermark[WATERMARK_HEIGHT][WATERMARK_WIDTH] = {0};

    // Extract the watermark from the image
    extractWatermark(image, extractedWatermark, 4, 4);
    printf("\nExtracted Watermark:\n");
    printWatermark(extractedWatermark);

    return 0;
}