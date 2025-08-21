//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 5
#define HEIGHT 5
#define MAX_VALUE 255

// Function to print the current state of the image
void printImage(int image[HEIGHT][WIDTH]) {
    printf("Current Image State:\n");
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            printf("%3d ", image[i][j]);
        }
        printf("\n");
    }
}

// Function to embed the watermark into the original image using LSB
void embedWatermark(int image[HEIGHT][WIDTH], const char *watermark) {
    int len = strlen(watermark);
    int bitPosition = 0;

    // Embed the watermark bit by bit
    for(int i = 0; i < HEIGHT && bitPosition < len * 8; i++) {
        for(int j = 0; j < WIDTH && bitPosition < len * 8; j++) {
            // Extract the current bit to embed
            int bit = (watermark[bitPosition / 8] >> (7 - (bitPosition % 8))) & 1;
            
            // Modify the LSB of the pixel to embed the bit
            if (image[i][j] % 2 != bit) {
                image[i][j] += (bit == 1) ? 1 : -1;  // Set LSB to the watermark bit
            }
            bitPosition++;
        }
    }
}

// Function to extract the watermark from the image
void extractWatermark(int image[HEIGHT][WIDTH], char *watermark, int watermarkSize) {
    memset(watermark, 0, watermarkSize);
    int bitPosition = 0;

    // Extract the watermark bit by bit
    for(int i = 0; i < HEIGHT && bitPosition < watermarkSize * 8; i++) {
        for(int j = 0; j < WIDTH && bitPosition < watermarkSize * 8; j++) {
            // Get the LSB of the pixel
            int bit = image[i][j] % 2;

            // Set the corresponding bit in the watermark
            watermark[bitPosition / 8] |= (bit << (7 - (bitPosition % 8)));
            bitPosition++;
        }
    }
}

int main() {
    int image[HEIGHT][WIDTH] = {
        { 12, 135, 23, 67, 90 },
        { 200, 245, 60, 70, 88 },
        { 45, 67, 190, 125, 110 },
        { 18, 22, 80, 90, 29 },
        { 35, 140, 150, 160, 200 }
    };

    const char *watermark = "Hi";
    char extractedWatermark[10] = {0};  // Buffer to store the extracted watermark

    printf("Original Image:\n");
    printImage(image);

    // Embed the watermark into the image
    embedWatermark(image, watermark);
    printf("\nAfter Embedding Watermark:\n");
    printImage(image);

    // Extract the watermark from the image
    extractWatermark(image, extractedWatermark, strlen(watermark));
    printf("\nExtracted Watermark: %s\n", extractedWatermark);
    
    return 0;
}