//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WATERMARK_SIZE 10
#define IMAGE_WIDTH 1024
#define IMAGE_HEIGHT 768

int main() {
    unsigned char watermark[WATERMARK_SIZE] = "Watermark";
    unsigned char image[IMAGE_WIDTH * IMAGE_HEIGHT];
    int i, j, k;

    // Generate random image
    for (i = 0; i < IMAGE_HEIGHT; i++) {
        for (j = 0; j < IMAGE_WIDTH; j++) {
            image[i * IMAGE_WIDTH + j] = rand() % 256;
        }
    }

    // Embed watermark
    for (i = 0; i < IMAGE_HEIGHT; i++) {
        for (j = 0; j < IMAGE_WIDTH; j++) {
            if (i % 8 == 0 && j % 8 == 0) {
                k = 0;
                while (k < WATERMARK_SIZE && i < IMAGE_HEIGHT && j < IMAGE_WIDTH) {
                    if (watermark[k] == 0) {
                        image[i * IMAGE_WIDTH + j] += 32;
                    } else {
                        image[i * IMAGE_WIDTH + j] -= 32;
                    }
                    k++;
                    j++;
                }
            }
        }
    }

    // Save image and watermark
    FILE *fp;
    fp = fopen("watermarked_image.bmp", "wb");
    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    fwrite(image, IMAGE_WIDTH * IMAGE_HEIGHT, 1, fp);
    fclose(fp);

    printf("Watermark embedded successfully!\n");

    return 0;
}