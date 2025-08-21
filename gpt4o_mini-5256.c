//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define WATERMARK_SIZE 32
#define IMAGE_SIZE 512

// Function to apply watermark to the image
void applyWatermark(uint8_t *image, const char *watermark) {
    size_t watermarkLength = strlen(watermark);
    if (watermarkLength > WATERMARK_SIZE) {
        fprintf(stderr, "Watermark exceeds maximum size of %d characters.\n", WATERMARK_SIZE);
        exit(EXIT_FAILURE);
    }
    
    // Embed watermark into the LSB of the first few pixels
    for (size_t i = 0; i < watermarkLength; i++) {
        image[i] = (image[i] & 0xFE) | ((watermark[i] & 0x01) ? 0x01 : 0x00);
    }
}

// Function to extract watermark from the image
void extractWatermark(uint8_t *image, char *watermark) {
    for (size_t i = 0; i < WATERMARK_SIZE; i++) {
        watermark[i] = (image[i] & 0x01) ? '1' : '0';
    }
    watermark[WATERMARK_SIZE] = '\0'; // Null terminate
}

// Function to display image array (for demonstration)
void displayImage(const uint8_t *image) {
    printf("Image Data: ");
    for (int i = 0; i < IMAGE_SIZE; i++) {
        printf("%02X ", image[i]);
        if ((i + 1) % 16 == 0) {
            printf("\n");
        }
    }
    printf("\n");
}

// Function to generate a simulated image
void createDummyImage(uint8_t *image) {
    for (int i = 0; i < IMAGE_SIZE; i++) {
        image[i] = i % 256; // simple pattern for demonstration
    }
}

int main() {
    uint8_t image[IMAGE_SIZE];
    char watermark[WATERMARK_SIZE + 1] = "HelloWatermark12345";
    char extractedWatermark[WATERMARK_SIZE + 1];

    // Step 1: Create dummy image
    createDummyImage(image);
    printf("Original Image:\n");
    displayImage(image);

    // Step 2: Apply watermark
    applyWatermark(image, watermark);
    printf("Image After Watermarking:\n");
    displayImage(image);

    // Step 3: Extract watermark
    extractWatermark(image, extractedWatermark);
    printf("Extracted Watermark: %s\n", extractedWatermark);

    return 0;
}