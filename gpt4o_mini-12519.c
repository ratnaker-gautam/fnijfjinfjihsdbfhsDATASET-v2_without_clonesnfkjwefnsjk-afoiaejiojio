//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdint.h>

// Constants
#define WATERMARK_SIZE 8   // Size of the watermark
#define IMAGE_WIDTH 512    // Width of the image
#define IMAGE_HEIGHT 512   // Height of the image
#define MAX_PIXEL_VALUE 255

// Functions Prototypes
void embedWatermark(uint8_t image[IMAGE_HEIGHT][IMAGE_WIDTH], const char *watermark);
void extractWatermark(uint8_t image[IMAGE_HEIGHT][IMAGE_WIDTH], char *watermark);
void generateRandomImage(uint8_t image[IMAGE_HEIGHT][IMAGE_WIDTH]);
void printImage(uint8_t image[IMAGE_HEIGHT][IMAGE_WIDTH]);

// Main Function
int main() {
    uint8_t image[IMAGE_HEIGHT][IMAGE_WIDTH];
    char watermark[WATERMARK_SIZE + 1] = "SECURE12"; // Sample watermark
    char extracted[WATERMARK_SIZE + 1] = {0};

    generateRandomImage(image);
    printf("Original Image:\n");
    printImage(image);

    embedWatermark(image, watermark);
    printf("\nImage after embedding watermark:\n");
    printImage(image);

    extractWatermark(image, extracted);
    printf("\nExtracted Watermark: %s\n", extracted);

    return 0;
}

// Function to embed the watermark into the image
void embedWatermark(uint8_t image[IMAGE_HEIGHT][IMAGE_WIDTH], const char *watermark) {
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        int x = i % IMAGE_WIDTH;
        int y = i / IMAGE_WIDTH;

        // Insert watermark character into the least significant bit of the pixel
        image[y][x] = (image[y][x] & ~1) | ((watermark[i] >> 7) & 1);
    }
}

// Function to extract the watermark from the image
void extractWatermark(uint8_t image[IMAGE_HEIGHT][IMAGE_WIDTH], char *watermark) {
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        int x = i % IMAGE_WIDTH;
        int y = i / IMAGE_WIDTH;

        // Read the least significant bit of the pixel to reconstruct the watermark
        watermark[i] = ((image[y][x] & 1) << 7) | (watermark[i] >> 1);
    }
    watermark[WATERMARK_SIZE] = '\0'; // Null-terminate the string
}

// Function to generate a random image
void generateRandomImage(uint8_t image[IMAGE_HEIGHT][IMAGE_WIDTH]) {
    for (int i = 0; i < IMAGE_HEIGHT; i++) {
        for (int j = 0; j < IMAGE_WIDTH; j++) {
            image[i][j] = rand() % (MAX_PIXEL_VALUE + 1);
        }
    }
}

// Function to print the image (for debugging)
void printImage(uint8_t image[IMAGE_HEIGHT][IMAGE_WIDTH]) {
    for (int i = 0; i < IMAGE_HEIGHT; i++) {
        for (int j = 0; j < IMAGE_WIDTH; j++) {
            printf("%3d ", image[i][j]);
        }
        printf("\n");
    }
}