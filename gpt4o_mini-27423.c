//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define WATERMARK_SIZE 8
#define MAX_DIMENSION 100
#define MAX_LENGTH 256

void embedWatermark(uint8_t image[MAX_DIMENSION][MAX_DIMENSION][3], const char* watermark, int width, int height) {
    int len = strlen(watermark);
    if (len > WATERMARK_SIZE) {
        fprintf(stderr, "Watermark size exceeds maximum limit.\n");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < len; i++) {
        for (int bit = 0; bit < 8; bit++) {
            int x = i / width;
            int y = (i % width) * 8 + bit;
            if (x < height && y < width * 8) {
                image[x][y / 3][y % 3] = (image[x][y / 3][y % 3] & ~1) | ((watermark[i] >> (7 - bit)) & 1);
            }
        }
    }
}

void extractWatermark(const uint8_t image[MAX_DIMENSION][MAX_DIMENSION][3], char* watermark, int width, int height) {
    memset(watermark, 0, WATERMARK_SIZE + 1);

    for (int i = 0; i < WATERMARK_SIZE; i++) {
        for (int bit = 0; bit < 8; bit++) {
            int x = i / width;
            int y = (i % width) * 8 + bit;
            if (x < height && y < width * 8) {
                watermark[i] |= ((image[x][y / 3][y % 3] & 1) << (7 - bit));
            }
        }
    }
}

void printImage(uint8_t image[MAX_DIMENSION][MAX_DIMENSION][3], int width, int height) {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            printf("(%3d, %3d, %3d) ", image[i][j][0], image[i][j][1], image[i][j][2]);
        }
        printf("\n");
    }
}

int main() {
    uint8_t image[MAX_DIMENSION][MAX_DIMENSION][3] = {{{0}}};
    int width = 10, height = 10;

    // Initialize image with sample data
    for (int i = 0; i < height; i++)
        for (int j = 0; j < width; j++) {
            image[i][j][0] = (i + j) * 8;     // Red
            image[i][j][1] = (i + j) * 12;    // Green
            image[i][j][2] = (i + j) * 16;    // Blue
        }

    printf("Original Image:\n");
    printImage(image, width, height);

    const char* watermark = "WATERMARK";
    embedWatermark(image, watermark, width, height);
    
    printf("\nImage after embedding watermark:\n");
    printImage(image, width, height);
    
    char extractedWatermark[WATERMARK_SIZE + 1];
    extractWatermark(image, extractedWatermark, width, height);
    
    printf("\nExtracted Watermark: '%s'\n", extractedWatermark);
    
    return 0;
}