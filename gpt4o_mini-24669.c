//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define IMAGE_WIDTH 256
#define IMAGE_HEIGHT 256
#define WATERMARK_SIZE 32

typedef uint8_t Pixel;

// Structure to represent an image
typedef struct {
    Pixel pixels[IMAGE_HEIGHT][IMAGE_WIDTH];
} Image;

void generate_random_image(Image *img) {
    for (int i = 0; i < IMAGE_HEIGHT; ++i) {
        for (int j = 0; j < IMAGE_WIDTH; ++j) {
            img->pixels[i][j] = rand() % 256; // Random grayscale pixel value
        }
    }
}

void generate_watermark(uint8_t watermark[WATERMARK_SIZE][WATERMARK_SIZE]) {
    for (int i = 0; i < WATERMARK_SIZE; ++i) {
        for (int j = 0; j < WATERMARK_SIZE; ++j) {
            watermark[i][j] = (i + j) % 2; // Simple checkerboard pattern
        }
    }
}

void embed_watermark(Image *img, uint8_t watermark[WATERMARK_SIZE][WATERMARK_SIZE], int start_x, int start_y) {
    for (int i = 0; i < WATERMARK_SIZE; ++i) {
        for (int j = 0; j < WATERMARK_SIZE; ++j) {
            if (start_x + i < IMAGE_HEIGHT && start_y + j < IMAGE_WIDTH) {
                img->pixels[start_x + i][start_y + j] = 
                    (img->pixels[start_x + i][start_y + j] & 0xFE) | watermark[i][j]; // Embed watermark using LSB
            }
        }
    }
}

void extract_watermark(Image *img, uint8_t extracted_watermark[WATERMARK_SIZE][WATERMARK_SIZE], int start_x, int start_y) {
    for (int i = 0; i < WATERMARK_SIZE; ++i) {
        for (int j = 0; j < WATERMARK_SIZE; ++j) {
            if (start_x + i < IMAGE_HEIGHT && start_y + j < IMAGE_WIDTH) {
                extracted_watermark[i][j] = img->pixels[start_x + i][start_y + j] & 0x01; // Extract LSB
            }
        }
    }
}

void display_image(const Image *img) {
    for (int i = 0; i < IMAGE_HEIGHT; ++i) {
        for (int j = 0; j < IMAGE_WIDTH; ++j) {
            printf("%3d ", img->pixels[i][j]);
        }
        printf("\n");
    }
}

void display_watermark(uint8_t watermark[WATERMARK_SIZE][WATERMARK_SIZE]) {
    for (int i = 0; i < WATERMARK_SIZE; ++i) {
        for (int j = 0; j < WATERMARK_SIZE; ++j) {
            printf("%d ", watermark[i][j]);
        }
        printf("\n");
    }
}

int main() {
    Image img;
    uint8_t watermark[WATERMARK_SIZE][WATERMARK_SIZE];
    uint8_t extracted_watermark[WATERMARK_SIZE][WATERMARK_SIZE];

    // Seed random number generator
    srand((unsigned int)time(NULL));

    // Generate random image
    generate_random_image(&img);
    
    // Display the original image
    printf("Original Image:\n");
    display_image(&img);

    // Generate a simple watermark
    generate_watermark(watermark);

    // Embed the watermark at position (10,10)
    embed_watermark(&img, watermark, 10, 10);
    printf("\nImage after watermark embedding:\n");
    display_image(&img);

    // Extract the watermark
    extract_watermark(&img, extracted_watermark, 10, 10);
    printf("\nExtracted Watermark:\n");
    display_watermark(extracted_watermark);

    // Verify that the extracted watermark matches the original
    printf("\nWatermark verification: ");
    if (memcmp(watermark, extracted_watermark, sizeof(watermark)) == 0) {
        printf("Success! Watermark matched.\n");
    } else {
        printf("Failure! Watermark did not match.\n");
    }

    return 0;
}