//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define WIDTH 8
#define HEIGHT 8
#define WATERMARK_SIZE 4

void print_image(uint8_t image[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%3d ", image[i][j]);
        }
        printf("\n");
    }
}

void embed_watermark(uint8_t image[HEIGHT][WIDTH], uint8_t watermark[WATERMARK_SIZE]) {
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        int row = i / WIDTH;
        int col = i % WIDTH;

        if (row < HEIGHT && col < WIDTH) {
            // Embed the watermark bit in the least significant bit of the pixel value
            image[row][col] = (image[row][col] & ~1) | (watermark[i] & 1);
        }
    }
}

void extract_watermark(uint8_t image[HEIGHT][WIDTH], uint8_t watermark[WATERMARK_SIZE]) {
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        int row = i / WIDTH;
        int col = i % WIDTH;

        if (row < HEIGHT && col < WIDTH) {
            // Extract the least significant bit to retrieve watermark
            watermark[i] = image[row][col] & 1;
        }
    }
}

int main() {
    uint8_t image[HEIGHT][WIDTH] = {
        {255, 255, 255, 255, 255, 255, 255, 255},
        {255, 200, 200, 200, 200, 200, 255, 255},
        {255, 200, 150, 150, 150, 200, 255, 255},
        {255, 200, 150, 100, 150, 200, 255, 255},
        {255, 200, 150, 150, 150, 200, 255, 255},
        {255, 200, 200, 200, 200, 200, 255, 255},
        {255, 255, 255, 255, 255, 255, 255, 255},
        {255, 255, 255, 255, 255, 255, 255, 255}
    };

    uint8_t watermark[WATERMARK_SIZE] = {1, 0, 1, 1}; // Example binary watermark

    printf("Original Image:\n");
    print_image(image);

    printf("\nEmbedding Watermark...\n");
    embed_watermark(image, watermark);

    printf("Image after embedding watermark:\n");
    print_image(image);

    uint8_t extracted_watermark[WATERMARK_SIZE] = {0};
    printf("\nExtracting Watermark...\n");
    extract_watermark(image, extracted_watermark);

    printf("Extracted Watermark:\n");
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        printf("%d ", extracted_watermark[i]);
    }
    printf("\n");

    return 0;
}