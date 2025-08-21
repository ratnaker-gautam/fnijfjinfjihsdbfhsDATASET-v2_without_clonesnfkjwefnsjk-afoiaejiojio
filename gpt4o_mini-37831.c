//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define IMAGE_WIDTH 256
#define IMAGE_HEIGHT 256
#define WATERMARK_SIZE 16

void generateImage(uint8_t image[IMAGE_HEIGHT][IMAGE_WIDTH]) {
    for (int i = 0; i < IMAGE_HEIGHT; i++) {
        for (int j = 0; j < IMAGE_WIDTH; j++) {
            image[i][j] = rand() % 256; // Random grayscale pixel
        }
    }
}

void displayImage(uint8_t image[IMAGE_HEIGHT][IMAGE_WIDTH]) {
    for (int i = 0; i < IMAGE_HEIGHT; i++) {
        for (int j = 0; j < IMAGE_WIDTH; j++) {
            printf("%3d ", image[i][j]);
        }
        printf("\n");
    }
}

void generateWatermark(uint8_t watermark[WATERMARK_SIZE][WATERMARK_SIZE]) {
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        for (int j = 0; j < WATERMARK_SIZE; j++) {
            watermark[i][j] = (rand() % 2) * 255; // Random binary watermark
        }
    }
}

void embedWatermark(uint8_t image[IMAGE_HEIGHT][IMAGE_WIDTH], uint8_t watermark[WATERMARK_SIZE][WATERMARK_SIZE], int x, int y) {
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        for (int j = 0; j < WATERMARK_SIZE; j++) {
            if (watermark[i][j] == 255) {
                image[y + i][x + j] = (image[y + i][x + j] & 0xFE) | 1; // Set the least significant bit
            }
            else {
                image[y + i][x + j] = (image[y + i][x + j] & 0xFE); // Keep LSB as 0
            }
        }
    }
}

void extractWatermark(uint8_t image[IMAGE_HEIGHT][IMAGE_WIDTH], uint8_t extracted[WATERMARK_SIZE][WATERMARK_SIZE], int x, int y) {
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        for (int j = 0; j < WATERMARK_SIZE; j++) {
            extracted[i][j] = (image[y + i][x + j] & 1) * 255; // Extract LSB
        }
    }
}

void displayWatermark(uint8_t watermark[WATERMARK_SIZE][WATERMARK_SIZE]) {
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        for (int j = 0; j < WATERMARK_SIZE; j++) {
            printf("%3d ", watermark[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator

    uint8_t image[IMAGE_HEIGHT][IMAGE_WIDTH];
    uint8_t watermark[WATERMARK_SIZE][WATERMARK_SIZE];
    uint8_t extracted[WATERMARK_SIZE][WATERMARK_SIZE];

    // Generate random image
    generateImage(image);
    printf("Original Image:\n");
    displayImage(image);

    // Generate watermark
    generateWatermark(watermark);
    printf("Watermark:\n");
    displayWatermark(watermark);

    // Embed watermark into image at position (0,0)
    embedWatermark(image, watermark, 0, 0);
    printf("Image with Watermark Embedded:\n");
    displayImage(image);

    // Extract watermark from image
    extractWatermark(image, extracted, 0, 0);
    printf("Extracted Watermark from Image:\n");
    displayWatermark(extracted);

    return 0;
}