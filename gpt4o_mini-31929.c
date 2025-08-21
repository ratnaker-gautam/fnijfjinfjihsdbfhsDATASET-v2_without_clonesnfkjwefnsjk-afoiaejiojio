//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 10
#define HEIGHT 10
#define MAX_WATERMARK_LENGTH 50

// Function prototypes
void embedWatermark(unsigned char image[HEIGHT][WIDTH], const char *watermark);
void extractWatermark(unsigned char image[HEIGHT][WIDTH], char *watermark);

int main() {
    unsigned char image[HEIGHT][WIDTH] = {
        {100, 110, 120, 130, 140, 150, 160, 170, 180, 190},
        {200, 210, 220, 230, 240, 250, 255, 255, 255, 250},
        {240, 230, 220, 210, 200, 190, 180, 170, 160, 150},
        {140, 130, 120, 110, 100, 90, 80, 70, 60, 50},
        {0, 10, 20, 30, 40, 50, 60, 70, 80, 90},
        {100, 110, 120, 130, 140, 150, 160, 170, 180, 190},
        {200, 210, 220, 230, 240, 250, 255, 255, 255, 250},
        {240, 230, 220, 210, 200, 190, 180, 170, 160, 150},
        {140, 130, 120, 110, 100, 90, 80, 70, 60, 50},
        {0, 10, 20, 30, 40, 50, 60, 70, 80, 90}
    };

    char watermark[MAX_WATERMARK_LENGTH];
    printf("Enter a watermark to embed (max %d characters): ", MAX_WATERMARK_LENGTH - 1);
    fgets(watermark, MAX_WATERMARK_LENGTH, stdin);
    watermark[strcspn(watermark, "\n")] = 0;  // Remove newline character

    printf("Embedding watermark...\n");
    embedWatermark(image, watermark);
    
    printf("Watermark embedded. Extracting watermark...\n");
    char extractedWatermark[MAX_WATERMARK_LENGTH];
    extractWatermark(image, extractedWatermark);

    printf("Extracted Watermark: %s\n", extractedWatermark);
    
    return 0;
}

void embedWatermark(unsigned char image[HEIGHT][WIDTH], const char *watermark) {
    int len = strlen(watermark);
    int bit = 0;
    int watermark_bit;

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (bit < len * 8) {
                // Extracting one bit from watermark
                watermark_bit = (watermark[bit / 8] >> (7 - (bit % 8))) & 1;
                
                // Modify the LSB of the image pixel to embed the watermark bit
                if (watermark_bit) {
                    image[i][j] |= 1;  // Set LSB to 1
                } else {
                    image[i][j] &= ~1; // Set LSB to 0
                }
                bit++;
            }
        }
    }
}

void extractWatermark(unsigned char image[HEIGHT][WIDTH], char *watermark) {
    int bit = 0;

    memset(watermark, 0, MAX_WATERMARK_LENGTH); // Clear the watermark array
    
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (bit < MAX_WATERMARK_LENGTH * 8) {
                // Read the LSB of the pixel
                int watermark_bit = image[i][j] & 1;
                
                // Set the corresponding bit in the watermark
                watermark[bit / 8] |= (watermark_bit << (7 - (bit % 8)));
                bit++;
            }
        }
    }
    
    // Remove trailing zero bytes from the watermark
    for (int i = MAX_WATERMARK_LENGTH - 1; i >= 0; i--) {
        if (watermark[i] != 0) {
            watermark[i + 1] = '\0'; // null terminate after the last non-zero byte
            break;
        }
    }
}