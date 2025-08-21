//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 128

void embedWatermark(unsigned char *imageData, const char *watermark, int width, int height);
void extractWatermark(unsigned char *imageData, char *watermark, int width, int height);

int main() {
    int imgWidth = 4;
    int imgHeight = 4;
    unsigned char image[16] = {0, 255, 255, 0,   // Some arbitrary RGB values
                                255, 0, 0, 0,
                                255, 255, 255, 255,
                                0, 0, 255, 0};

    char watermark[MAX_SIZE] = "WATERMARK";
    
    printf("Original Image Data:\n");
    for (int i = 0; i < imgWidth * imgHeight; i++) {
        printf("%u ", image[i]);
    }
    printf("\n\n");

    embedWatermark(image, watermark, imgWidth, imgHeight);
    
    printf("Image Data After Watermarking:\n");
    for (int i = 0; i < imgWidth * imgHeight; i++) {
        printf("%u ", image[i]);
    }
    printf("\n\n");

    char extracted[MAX_SIZE];
    extractWatermark(image, extracted, imgWidth, imgHeight);
    
    printf("Extracted Watermark: %s\n", extracted);

    return 0;
}

// The watermarking function embeds data in the least significant bit (LSB).
void embedWatermark(unsigned char *imageData, const char *watermark, int width, int height) {
    int length = strlen(watermark);
    int index = 0;

    for (int i = 0; i < width * height && index < length; i++) {
        imageData[i] = (imageData[i] & 0xFE) | ((watermark[index] >> (i % 8)) & 0x01);
        if (i % 8 == 7) {
            index++;
        }
    }
}

// The extraction function retrieves embedded data from the least significant bit (LSB).
void extractWatermark(unsigned char *imageData, char *watermark, int width, int height) {
    int index = 0;
    memset(watermark, '\0', MAX_SIZE); // Clear the watermark buffer

    for (int i = 0; i < width * height; i++) {
        if (i % 8 == 0 && index < MAX_SIZE - 1) {
            watermark[index] = 0; // Initialize the character
        }
        watermark[index] |= ((imageData[i] & 0x01) << (i % 8));
        if (i % 8 == 7) {
            index++;
        }
    }
}

// A function to display the image as a matrix (for visualization purposes).
void displayImage(unsigned char *imageData, int width, int height) {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            printf("%u ", imageData[i * width + j]);
        }
        printf("\n");
    }
}