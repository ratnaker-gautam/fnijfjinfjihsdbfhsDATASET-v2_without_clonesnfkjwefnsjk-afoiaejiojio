//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

// Define the watermark
#define WATERMARK "WATERMARK"

// Function to embed a watermark in a grayscale image
void embedWatermark(uint8_t *image, int width, int height) {
    int watermarkLength = strlen(WATERMARK);
    for (int i = 0; i < watermarkLength; ++i) {
        // Create a simple pattern of embedding
        int x = rand() % width;
        int y = rand() % height;
        image[y * width + x] = (image[y * width + x] & 0xFE) | (WATERMARK[i] & 0x01); // Modify least significant bit
    }
}

// Function to extract the watermark from the image
void extractWatermark(uint8_t *image, int width, int height, char *extractedWatermark, int maxLength) {
    for (int i = 0; i < maxLength; ++i) {
        int x = rand() % width;
        int y = rand() % height;
        extractedWatermark[i] = (image[y * width + x] & 0x01) + '0'; // Read least significant bit
    }
    extractedWatermark[maxLength] = '\0'; // Null terminate
}

// Function to display image for debugging (placeholder for a real image display)
void displayImage(uint8_t *image, int width, int height) {
    printf("Image Data:\n");
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            printf("%3d ", image[y * width + x]);
        }
        printf("\n");
    }
}

int main() {
    int width = 8;      // Image width (in pixels)
    int height = 8;     // Image height (in pixels)
    int size = width * height;

    // Allocate memory for the image
    uint8_t *image = (uint8_t *)malloc(size * sizeof(uint8_t));
    if (!image) {
        fprintf(stderr, "Memory allocation failed!\n");
        return 1;
    }

    // Initialize the image with random values (simulating a grayscale image)
    for (int i = 0; i < size; ++i) {
        image[i] = rand() % 256; // grayscale values
    }

    // Display the original image
    printf("Original Image:\n");
    displayImage(image, width, height);

    // Embed the watermark
    embedWatermark(image, width, height);
    printf("\nEmbedded Watermark:\n");

    // Display image after watermarking
    displayImage(image, width, height);

    // Extract the watermark
    char extractedWatermark[256];
    extractWatermark(image, width, height, extractedWatermark, strlen(WATERMARK));
    printf("\nExtracted Watermark: %s\n", extractedWatermark);

    // Clean up
    free(image);
    return 0;
}