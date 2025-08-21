//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define WIDTH 512
#define HEIGHT 512
#define MAX_VALUE 255
#define THRESHOLD 128

int main() {
    int i, j, k;
    unsigned char image[WIDTH * HEIGHT];
    unsigned char watermark[WIDTH * HEIGHT];
    unsigned char watermarked_image[WIDTH * HEIGHT];
    FILE *fp;

    // Load image and watermark
    fp = fopen("image.bmp", "rb");
    if (fp == NULL) {
        printf("Error: Cannot open image file.\n");
        exit(1);
    }
    fread(image, sizeof(unsigned char), WIDTH * HEIGHT, fp);
    fclose(fp);

    fp = fopen("watermark.bmp", "rb");
    if (fp == NULL) {
        printf("Error: Cannot open watermark file.\n");
        exit(1);
    }
    fread(watermark, sizeof(unsigned char), WIDTH * HEIGHT, fp);
    fclose(fp);

    // Apply digital watermarking
    for (i = 0; i < WIDTH * HEIGHT; i++) {
        watermarked_image[i] = watermark[i];
    }

    for (i = 0; i < WIDTH * HEIGHT; i++) {
        if (image[i] > THRESHOLD) {
            for (j = 0; j < 8; j++) {
                k = (i / 8) * 8 + j;
                watermarked_image[k] = (watermarked_image[k] + image[i]) / 2;
            }
        }
    }

    // Save watermarked image
    fp = fopen("watermarked_image.bmp", "wb");
    if (fp == NULL) {
        printf("Error: Cannot create watermarked image file.\n");
        exit(1);
    }
    fwrite(watermarked_image, sizeof(unsigned char), WIDTH * HEIGHT, fp);
    fclose(fp);

    printf("Digital watermarking completed successfully.\n");

    return 0;
}