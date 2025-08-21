//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WATERMARK_SIZE 1024
#define IMAGE_SIZE 1024*1024

// Embed watermark into the image
void embedWatermark(unsigned char *image, unsigned char *watermark) {
    int i, j;
    for (i = 0; i < IMAGE_SIZE; i++) {
        image[i] += watermark[i % WATERMARK_SIZE];
    }
}

// Extract watermark from the image
void extractWatermark(unsigned char *image, unsigned char *watermark) {
    int i, j;
    for (i = 0; i < IMAGE_SIZE; i++) {
        watermark[i % WATERMARK_SIZE] += image[i];
    }
}

// Plot the histogram of the image
void plotHistogram(unsigned char *image) {
    int i, j;
    int histogram[256];
    for (i = 0; i < 256; i++) {
        histogram[i] = 0;
    }
    for (i = 0; i < IMAGE_SIZE; i++) {
        histogram[image[i]]++;
    }
    for (i = 0; i < 256; i++) {
        printf("%d ", histogram[i]);
    }
    printf("\n");
}

// Main function
int main() {
    // Create a dummy image
    unsigned char image[IMAGE_SIZE];
    for (int i = 0; i < IMAGE_SIZE; i++) {
        image[i] = rand() % 256;
    }

    // Create a dummy watermark
    unsigned char watermark[WATERMARK_SIZE];
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        watermark[i] = rand() % 256;
    }

    // Embed watermark into the image
    embedWatermark(image, watermark);

    // Plot the histogram of the original image
    plotHistogram(image);

    // Extract watermark from the image
    unsigned char extractedWatermark[WATERMARK_SIZE];
    extractWatermark(image, extractedWatermark);

    // Plot the histogram of the watermarked image
    plotHistogram(image);

    // Compare the original and extracted watermarks
    int i;
    int different = 0;
    for (i = 0; i < WATERMARK_SIZE; i++) {
        if (watermark[i] != extractedWatermark[i]) {
            different = 1;
            break;
        }
    }

    if (different) {
        printf("Watermarks do not match!\n");
    } else {
        printf("Watermarks match!\n");
    }

    return 0;
}