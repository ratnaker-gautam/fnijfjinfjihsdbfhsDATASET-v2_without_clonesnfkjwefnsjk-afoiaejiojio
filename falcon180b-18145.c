//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define IMAGE_WIDTH 512
#define IMAGE_HEIGHT 512
#define IMAGE_SIZE (IMAGE_WIDTH * IMAGE_HEIGHT)
#define WATERMARK_WIDTH 64
#define WATERMARK_HEIGHT 64
#define WATERMARK_SIZE (WATERMARK_WIDTH * WATERMARK_HEIGHT)

typedef struct {
    unsigned char data[IMAGE_SIZE];
} Image;

typedef struct {
    unsigned char data[WATERMARK_SIZE];
} Watermark;

void generateWatermark(Watermark *watermark) {
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        watermark->data[i] = rand() % 256;
    }
}

void applyWatermark(Image *image, Watermark *watermark) {
    int watermarkX = (IMAGE_WIDTH - WATERMARK_WIDTH) / 2;
    int watermarkY = (IMAGE_HEIGHT - WATERMARK_HEIGHT) / 2;

    for (int i = 0; i < WATERMARK_WIDTH; i++) {
        for (int j = 0; j < WATERMARK_HEIGHT; j++) {
            int index = (watermarkY + j) * IMAGE_WIDTH + (watermarkX + i);
            image->data[index] ^= watermark->data[j * WATERMARK_WIDTH + i];
        }
    }
}

void printImage(Image *image) {
    for (int i = 0; i < IMAGE_HEIGHT; i++) {
        for (int j = 0; j < IMAGE_WIDTH; j++) {
            printf("%d ", image->data[(i * IMAGE_WIDTH) + j]);
        }
        printf("\n");
    }
}

int main() {
    Image image;
    Watermark watermark;

    generateWatermark(&watermark);
    applyWatermark(&image, &watermark);

    printf("Original Image:\n");
    printImage(&image);

    return 0;
}