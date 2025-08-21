//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

// Define constants for image size
#define WIDTH 8
#define HEIGHT 8

// Function to embed watermark into image data
void embedWatermark(uint8_t image[HEIGHT][WIDTH], const char *watermark, int w_len) {
    for (int i = 0; i < w_len && i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (watermark[i] & (1 << j)) {
                image[i][j] |= 1; // Embed watermark bit
            } else {
                image[i][j] &= ~1; // Clear the LSB if watermark bit is 0
            }
        }
    }
}

// Function to extract watermark from image data
void extractWatermark(uint8_t image[HEIGHT][WIDTH], char *watermark, int w_len) {
    for (int i = 0; i < w_len && i < HEIGHT; i++) {
        watermark[i] = 0; // Initialize watermark character
        for (int j = 0; j < WIDTH; j++) {
            if (image[i][j] & 1) {
                watermark[i] |= (1 << j); // Extract watermark bit
            }
        }
    }
}

// Function to display the image
void displayImage(uint8_t image[HEIGHT][WIDTH]) {
    printf("Image Structure:\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", (image[i][j] & 1)); // Show only LSB
        }
        printf("\n");
    }
}

// Function to print watermark
void printWatermark(const char *watermark, int w_len) {
    printf("Extracted Watermark: ");
    for (int i = 0; i < w_len; i++) {
        putchar(watermark[i]);
    }
    printf("\n");
}

// Main function
int main() {
    // Create a sample image (initialized to 0)
    uint8_t image[HEIGHT][WIDTH] = {0};

    // Define a watermark (can be any string with length <= HEIGHT)
    const char *watermarkString = "ABCD";
    int watermarkLength = strlen(watermarkString);

    // Embed the watermark into the image
    embedWatermark(image, watermarkString, watermarkLength);
    
    // Display the image with watermark embedded
    displayImage(image);

    // Prepare buffer for extracted watermark
    char extractedWatermark[HEIGHT] = {0};

    // Extract the watermark from the image
    extractWatermark(image, extractedWatermark, watermarkLength);

    // Print the extracted watermark
    printWatermark(extractedWatermark, watermarkLength);

    return 0; // Successful exit
}