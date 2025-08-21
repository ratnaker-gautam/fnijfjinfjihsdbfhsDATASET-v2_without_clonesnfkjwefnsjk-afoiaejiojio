//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 8
#define HEIGHT 8
#define WATERMARK_WIDTH 4
#define WATERMARK_HEIGHT 4

void printImage(int image[HEIGHT][WIDTH]) {
    printf("Image:\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }
}

void printWatermark(int watermark[WATERMARK_HEIGHT][WATERMARK_WIDTH]) {
    printf("Watermark:\n");
    for (int i = 0; i < WATERMARK_HEIGHT; i++) {
        for (int j = 0; j < WATERMARK_WIDTH; j++) {
            printf("%d ", watermark[i][j]);
        }
        printf("\n");
    }
}

void embedWatermark(int image[HEIGHT][WIDTH], int watermark[WATERMARK_HEIGHT][WATERMARK_WIDTH], int startX, int startY) {
    for (int i = 0; i < WATERMARK_HEIGHT; i++) {
        for (int j = 0; j < WATERMARK_WIDTH; j++) {
            if (startY + i < HEIGHT && startX + j < WIDTH) {
                // Embedding watermark using bitwise operations
                image[startY + i][startX + j] = (image[startY + i][startX + j] & 0xFE) | (watermark[i][j] & 0x01);
            }
        }
    }
}

void extractWatermark(int image[HEIGHT][WIDTH], int watermark[WATERMARK_HEIGHT][WATERMARK_WIDTH], int startX, int startY) {
    for (int i = 0; i < WATERMARK_HEIGHT; i++) {
        for (int j = 0; j < WATERMARK_WIDTH; j++) {
            if (startY + i < HEIGHT && startX + j < WIDTH) {
                // Extracting watermark using bitwise operations
                watermark[i][j] = image[startY + i][startX + j] & 0x01;
            }
        }
    }
}

int main() {
    int image[HEIGHT][WIDTH] = {
        {0, 1, 1, 0, 1, 0, 0, 1},
        {1, 0, 0, 1, 1, 1, 0, 0},
        {0, 1, 0, 0, 0, 1, 1, 0},
        {1, 1, 1, 0, 0, 0, 0, 1},
        {0, 0, 0, 1, 0, 1, 1, 0},
        {1, 0, 1, 0, 1, 0, 1, 1},
        {0, 1, 0, 0, 1, 1, 0, 0},
        {1, 1, 1, 1, 1, 0, 1, 0}
    };

    int watermark[WATERMARK_HEIGHT][WATERMARK_WIDTH] = {
        {1, 0, 0, 0},
        {0, 1, 1, 0},
        {0, 1, 1, 0},
        {0, 0, 0, 1}
    };

    printf("Original ");
    printImage(image);
    
    // Embed the watermark into the image starting from position (2, 2)
    embedWatermark(image, watermark, 2, 2);

    printf("\nAfter Embedding Watermark:\n");
    printImage(image);
    
    // Prepare a new array to hold the extracted watermark
    int extractedWatermark[WATERMARK_HEIGHT][WATERMARK_WIDTH] = {0};

    // Extract the watermark
    extractWatermark(image, extractedWatermark, 2, 2);

    printf("\nExtracted ");
    printWatermark(extractedWatermark);
    
    return 0;
}