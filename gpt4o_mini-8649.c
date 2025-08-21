//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1024

// Function to embed watermark into the image
void embedWatermark(unsigned char *image, const unsigned char *watermark, size_t imgSize, size_t wmSize) {
    for (size_t i = 0; i < wmSize && i < imgSize; i++) {
        image[i] = (image[i] & 0xFE) | (watermark[i] & 0x01); // LSB embedding
    }
}

// Function to extract watermark from the image
void extractWatermark(unsigned char *image, size_t imgSize, unsigned char *watermark, size_t wmSize) {
    for (size_t i = 0; i < wmSize && i < imgSize; i++) {
        watermark[i] = image[i] & 0x01; // Extract LSB
    }
}

// Function to display the watermark
void displayWatermark(unsigned char *watermark, size_t wmSize) {
    printf("Extracted Watermark: ");
    for (size_t i = 0; i < wmSize; i++) {
        printf("%u ", watermark[i]);
    }
    printf("\n");
}

// Function to create a sample image and watermark
void createSampleData(unsigned char *image, unsigned char *watermark, size_t size) {
    for (size_t i = 0; i < size; i++) {
        image[i] = rand() % 256; // Random pixel value
        if (i < size / 8) {
            watermark[i] = rand() % 2; // Random watermark bit (0 or 1)
        }
    }
}

int main() {
    // Seed random number generator
    srand((unsigned int)time(NULL));

    // Initialize image and watermark
    unsigned char image[MAX_SIZE] = {0};
    unsigned char watermark[MAX_SIZE / 8] = {0}; // Assuming watermark size is 1/8 the size of the image
    unsigned char extractedWM[MAX_SIZE / 8] = {0};

    // Create sample data
    createSampleData(image, watermark, MAX_SIZE);

    // Embed watermark into image
    embedWatermark(image, watermark, MAX_SIZE, MAX_SIZE / 8);

    printf("Watermark embedded into image successfully.\n");

    // Extract watermark from image
    extractWatermark(image, MAX_SIZE, extractedWM, MAX_SIZE / 8);

    // Display extracted watermark
    displayWatermark(extractedWM, MAX_SIZE / 8);

    return 0;
}