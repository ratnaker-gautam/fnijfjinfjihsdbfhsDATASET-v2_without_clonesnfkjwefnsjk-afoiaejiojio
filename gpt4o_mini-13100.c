//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1024
#define WATERMARK "TURING"

void embedWatermark(unsigned char *image, const char *watermark, int imgSize) {
    int watermarkLength = strlen(watermark);
    for (int i = 0; i < watermarkLength && i < imgSize; i++) {
        image[i] = (image[i] & 0xFE) | ((watermark[i] & 0x01) ? 1 : 0); // LSB encoding
    }
}

void extractWatermark(unsigned char *image, char *watermark, int watermarkLength) {
    for (int i = 0; i < watermarkLength; i++) {
        watermark[i] = (image[i] & 0x01) ? 1 : 0;
    }
}

void saveImage(const char *filename, unsigned char *image, int imgSize) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        perror("Error opening file for writing");
        exit(EXIT_FAILURE);
    }
    fwrite(image, sizeof(unsigned char), imgSize, file);
    fclose(file);
}

void loadImage(const char *filename, unsigned char *image, int imgSize) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Error opening file for reading");
        exit(EXIT_FAILURE);
    }
    fread(image, sizeof(unsigned char), imgSize, file);
    fclose(file);
}

int main() {
    unsigned char image[MAX_SIZE];
    char extractedWatermark[sizeof(WATERMARK)];
    
    // Simulating loading a grayscale image of 1024 bytes (can be adapted for real images)
    for (int i = 0; i < MAX_SIZE; i++) {
        image[i] = (unsigned char)(i % 256); // Placeholder image data
    }

    printf("Embedding watermark: '%s'\n", WATERMARK);
    embedWatermark(image, WATERMARK, MAX_SIZE);
    
    saveImage("watermarked_image.bin", image, MAX_SIZE);
    
    // Loading the image back
    printf("Loading watermarked image...\n");
    loadImage("watermarked_image.bin", image, MAX_SIZE);
    
    // Extracting the watermark
    extractWatermark(image, extractedWatermark, sizeof(WATERMARK));
    
    printf("Extracted watermark: '");
    for (int i = 0; i < sizeof(WATERMARK) - 1; i++) { // Exclude null terminator
        printf("%c", (extractedWatermark[i] ? '1' : '0'));
    }
    printf("'\n");

    return 0;
}