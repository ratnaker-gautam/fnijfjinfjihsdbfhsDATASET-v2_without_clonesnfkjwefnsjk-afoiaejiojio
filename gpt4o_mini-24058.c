//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 8
#define HEIGHT 8
#define WATERMARK_SIZE 4

// Function to print the image
void printImage(int image[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }
}

// Function to embed watermark
void embedWatermark(int image[HEIGHT][WIDTH], int watermark[WATERMARK_SIZE][WATERMARK_SIZE], int x_offset, int y_offset) {
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        for (int j = 0; j < WATERMARK_SIZE; j++) {
            image[y_offset + i][x_offset + j] ^= watermark[i][j];  // XOR operation to embed watermark
        }
    }
}

// Function to extract watermark
void extractWatermark(int image[HEIGHT][WIDTH], int watermark[WATERMARK_SIZE][WATERMARK_SIZE], int x_offset, int y_offset) {
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        for (int j = 0; j < WATERMARK_SIZE; j++) {
            watermark[i][j] = image[y_offset + i][x_offset + j] & 1;  // Extract the watermark using AND operation
        }
    }
}

// Main function
int main() {
    int image[HEIGHT][WIDTH] = {
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0}
    };

    int watermark[WATERMARK_SIZE][WATERMARK_SIZE] = {
        {1, 0, 0, 1},
        {0, 1, 1, 0},
        {0, 1, 1, 0},
        {1, 0, 0, 1}
    };

    printf("Original Image:\n");
    printImage(image);

    embedWatermark(image, watermark, 2, 2);
    printf("\nImage After Embedding Watermark:\n");
    printImage(image);

    int extractedWatermark[WATERMARK_SIZE][WATERMARK_SIZE];
    extractWatermark(image, extractedWatermark, 2, 2);
    
    printf("\nExtracted Watermark:\n");
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        for (int j = 0; j < WATERMARK_SIZE; j++) {
            printf("%d ", extractedWatermark[i][j]);
        }
        printf("\n");
    }
    
    return 0;
}