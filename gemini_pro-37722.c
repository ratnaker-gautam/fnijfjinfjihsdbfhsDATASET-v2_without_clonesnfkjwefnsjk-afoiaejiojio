//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>

#define IMG_WIDTH 512
#define IMG_HEIGHT 512

// Embed a watermark into an image
void embed_watermark(uint8_t *image, uint8_t *watermark, int size) {
    for (int i = 0; i < size; i++) {
        // Get the pixel value
        uint8_t pixel = image[i];

        // Extract the least significant bit of the pixel
        uint8_t lsb = pixel & 1;

        // Set the least significant bit of the pixel to the watermark bit
        pixel = (pixel & ~1) | (watermark[i] & 1);

        // Store the modified pixel value back in the image
        image[i] = pixel;
    }
}

// Extract a watermark from an image
void extract_watermark(uint8_t *image, uint8_t *watermark, int size) {
    for (int i = 0; i < size; i++) {
        // Get the pixel value
        uint8_t pixel = image[i];

        // Extract the least significant bit of the pixel
        uint8_t lsb = pixel & 1;

        // Store the least significant bit of the pixel in the watermark
        watermark[i] = lsb;
    }
}

int main() {
    // Create an image
    uint8_t image[IMG_WIDTH * IMG_HEIGHT];

    // Create a watermark
    uint8_t watermark[100];

    // Initialize the image with some data
    for (int i = 0; i < IMG_WIDTH * IMG_HEIGHT; i++) {
        image[i] = rand() % 256;
    }

    // Initialize the watermark with some data
    for (int i = 0; i < 100; i++) {
        watermark[i] = rand() % 256;
    }

    // Embed the watermark into the image
    embed_watermark(image, watermark, 100);

    // Extract the watermark from the image
    uint8_t extracted_watermark[100];
    extract_watermark(image, extracted_watermark, 100);

    // Check if the extracted watermark matches the original watermark
    int match = 1;
    for (int i = 0; i < 100; i++) {
        if (watermark[i] != extracted_watermark[i]) {
            match = 0;
            break;
        }
    }

    if (match) {
        printf("Watermark successfully extracted!\n");
    } else {
        printf("Watermark could not be extracted.\n");
    }

    return 0;
}