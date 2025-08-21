//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define IMAGE_WIDTH 256
#define IMAGE_HEIGHT 256
#define WATERMARK_WIDTH 64
#define WATERMARK_HEIGHT 64

// Function to apply digital watermark
void applyWatermark(uint8_t original[IMAGE_WIDTH][IMAGE_HEIGHT],
                    uint8_t watermark[WATERMARK_WIDTH][WATERMARK_HEIGHT],
                    uint8_t output[IMAGE_WIDTH][IMAGE_HEIGHT]) {
    for (int y = 0; y < IMAGE_HEIGHT; y++) {
        for (int x = 0; x < IMAGE_WIDTH; x++) {
            output[x][y] = original[x][y];
            
            // Add watermark in the bottom-right corner
            if (x >= (IMAGE_WIDTH - WATERMARK_WIDTH) && y >= (IMAGE_HEIGHT - WATERMARK_HEIGHT)) {
                int wx = x - (IMAGE_WIDTH - WATERMARK_WIDTH);
                int wy = y - (IMAGE_HEIGHT - WATERMARK_HEIGHT);
                
                // Blend the watermark with original
                output[x][y] = (original[x][y] + watermark[wx][wy]) / 2;
            }
        }
    }
}

// Function to generate a dummy image for testing
void generateImage(uint8_t image[IMAGE_WIDTH][IMAGE_HEIGHT]) {
    for (int y = 0; y < IMAGE_HEIGHT; y++) {
        for (int x = 0; x < IMAGE_WIDTH; x++) {
            image[x][y] = (x + y) % 256; // Simple gradient
        }
    }
}

// Function to generate a dummy watermark
void generateWatermark(uint8_t watermark[WATERMARK_WIDTH][WATERMARK_HEIGHT]) {
    for (int y = 0; y < WATERMARK_HEIGHT; y++) {
        for (int x = 0; x < WATERMARK_WIDTH; x++) {
            watermark[x][y] = (x * y) % 256; // Simple pattern
        }
    }
}

// Function to save the image (dummy function)
void saveImage(const char *filename, uint8_t image[IMAGE_WIDTH][IMAGE_HEIGHT]) {
    // For demo purposes, just print the filename
    printf("Saving image to %s...\n", filename);
    FILE *file = fopen(filename, "wb");
    if (!file) {
        perror("Failed to open file");
        return;
    }
    
    // Writing a simple header
    fprintf(file, "P5\n%d %d\n255\n", IMAGE_WIDTH, IMAGE_HEIGHT);
    fwrite(image, sizeof(uint8_t), IMAGE_WIDTH * IMAGE_HEIGHT, file);
    fclose(file);
}

// Main function
int main() {
    uint8_t original[IMAGE_WIDTH][IMAGE_HEIGHT];
    uint8_t watermark[WATERMARK_WIDTH][WATERMARK_HEIGHT];
    uint8_t output[IMAGE_WIDTH][IMAGE_HEIGHT];

    // Generate images
    generateImage(original);
    generateWatermark(watermark);

    // Apply watermark
    applyWatermark(original, watermark, output);

    // Save the output image
    saveImage("watermarked_image.pgm", output);

    printf("Watermarking completed successfully!\n");
    return 0;
}