//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define WIDTH 256
#define HEIGHT 256
#define WATERMARK_SIZE 16

void embed_watermark(uint8_t image[HEIGHT][WIDTH], uint8_t watermark[WATERMARK_SIZE][WATERMARK_SIZE]) {
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        for (int j = 0; j < WATERMARK_SIZE; j++) {
            image[i][j] = (image[i][j] & 0xFE) | (watermark[i][j] ? 1 : 0); // Embed watermark bit
        }
    }
}

void extract_watermark(uint8_t image[HEIGHT][WIDTH], uint8_t watermark[WATERMARK_SIZE][WATERMARK_SIZE]) {
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        for (int j = 0; j < WATERMARK_SIZE; j++) {
            watermark[i][j] = (image[i][j] & 0x01); // Extract watermark bit
        }
    }
}

void display_image(uint8_t image[HEIGHT][WIDTH]) {
    printf("Image:\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%3d ", image[i][j]);
        }
        printf("\n");
    }
}

void display_watermark(uint8_t watermark[WATERMARK_SIZE][WATERMARK_SIZE]) {
    printf("Watermark:\n");
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        for (int j = 0; j < WATERMARK_SIZE; j++) {
            printf("%d ", watermark[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Initialize image and watermark
    uint8_t image[HEIGHT][WIDTH] = {0};  // Grayscale image initialized to black
    uint8_t watermark[WATERMARK_SIZE][WATERMARK_SIZE] = {
        {1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0},
        {0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0},
        {1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1},
        {1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0},
        {0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0},
        {1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1},
        {1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0},
        {0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0},
        {1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1},
        {1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0},
        {0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0},
        {1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1},
        {1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0},
        {0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0},
        {1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1}
    };

    // Embed watermark into the image
    embed_watermark(image, watermark);
    
    // Display the modified image and the embedded watermark
    display_image(image);
    display_watermark(watermark);

    // Extract watermark from the image
    uint8_t extracted_watermark[WATERMARK_SIZE][WATERMARK_SIZE] = {0};
    extract_watermark(image, extracted_watermark);

    // Display the extracted watermark
    printf("Extracted Watermark:\n");
    display_watermark(extracted_watermark);

    return 0;
}