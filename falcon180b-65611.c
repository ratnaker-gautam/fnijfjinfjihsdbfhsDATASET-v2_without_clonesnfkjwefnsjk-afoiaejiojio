//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define IMAGE_WIDTH 512
#define IMAGE_HEIGHT 512
#define WATERMARK_WIDTH 64
#define WATERMARK_HEIGHT 64
#define WATERMARK_ALPHA 0.5

int main() {
    int i, j, k;
    unsigned char image[IMAGE_WIDTH * IMAGE_HEIGHT];
    unsigned char watermark[WATERMARK_WIDTH * WATERMARK_HEIGHT];

    // Load image
    FILE *fp = fopen("image.bmp", "rb");
    if (fp == NULL) {
        printf("Error: Could not open image file.\n");
        exit(1);
    }
    fread(image, 1, IMAGE_WIDTH * IMAGE_HEIGHT, fp);
    fclose(fp);

    // Load watermark
    fp = fopen("watermark.bmp", "rb");
    if (fp == NULL) {
        printf("Error: Could not open watermark file.\n");
        exit(1);
    }
    fread(watermark, 1, WATERMARK_WIDTH * WATERMARK_HEIGHT, fp);
    fclose(fp);

    // Apply watermark
    for (i = 0; i < IMAGE_WIDTH; i++) {
        for (j = 0; j < IMAGE_HEIGHT; j++) {
            for (k = 0; k < WATERMARK_WIDTH; k++) {
                int x = (i * IMAGE_WIDTH + j * WATERMARK_WIDTH) + k;
                int y = (j * IMAGE_WIDTH + i * WATERMARK_WIDTH) + k;
                if (x >= 0 && x < IMAGE_WIDTH && y >= 0 && y < IMAGE_HEIGHT) {
                    int alpha = WATERMARK_ALPHA * (watermark[k * WATERMARK_HEIGHT + j * WATERMARK_WIDTH] & 0xFF);
                    image[x * IMAGE_HEIGHT + y] = (image[x * IMAGE_HEIGHT + y] & 0x00FFFFFF) | (alpha << 24);
                }
            }
        }
    }

    // Save watermarked image
    fp = fopen("watermarked_image.bmp", "wb");
    if (fp == NULL) {
        printf("Error: Could not open watermarked image file.\n");
        exit(1);
    }
    fwrite(image, 1, IMAGE_WIDTH * IMAGE_HEIGHT, fp);
    fclose(fp);

    printf("Watermarked image saved as watermarked_image.bmp.\n");

    return 0;
}