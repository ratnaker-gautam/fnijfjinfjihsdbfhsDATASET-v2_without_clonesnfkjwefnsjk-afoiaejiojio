//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WATERMARK_WIDTH 100
#define WATERMARK_HEIGHT 100
#define IMAGE_WIDTH 512
#define IMAGE_HEIGHT 512
#define MAX_VALUE 255
#define WATERMARK_VALUE 50

int main() {
    int i, j;
    unsigned char image[IMAGE_WIDTH][IMAGE_HEIGHT];
    unsigned char watermark[WATERMARK_WIDTH][WATERMARK_HEIGHT];

    // Load the image
    FILE *fp = fopen("image.bmp", "rb");
    if (fp == NULL) {
        printf("Error loading image.\n");
        exit(1);
    }

    fread(image, sizeof(unsigned char), IMAGE_WIDTH * IMAGE_HEIGHT, fp);
    fclose(fp);

    // Load the watermark
    fp = fopen("watermark.bmp", "rb");
    if (fp == NULL) {
        printf("Error loading watermark.\n");
        exit(1);
    }

    fread(watermark, sizeof(unsigned char), WATERMARK_WIDTH * WATERMARK_HEIGHT, fp);
    fclose(fp);

    // Embed the watermark
    for (i = 0; i < WATERMARK_WIDTH; i++) {
        for (j = 0; j < WATERMARK_HEIGHT; j++) {
            int x = i + rand() % (IMAGE_WIDTH - WATERMARK_WIDTH);
            int y = j + rand() % (IMAGE_HEIGHT - WATERMARK_HEIGHT);

            if (watermark[i][j] == WATERMARK_VALUE) {
                image[x][y] = (image[x][y] + watermark[i][j]) / 2;
            }
        }
    }

    // Save the watermarked image
    fp = fopen("watermarked_image.bmp", "wb");
    if (fp == NULL) {
        printf("Error saving watermarked image.\n");
        exit(1);
    }

    fwrite(image, sizeof(unsigned char), IMAGE_WIDTH * IMAGE_HEIGHT, fp);
    fclose(fp);

    printf("Watermark embedded successfully!\n");

    return 0;
}