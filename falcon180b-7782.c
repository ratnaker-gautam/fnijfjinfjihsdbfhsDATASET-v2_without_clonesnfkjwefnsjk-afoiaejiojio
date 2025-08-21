//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 1024
#define HEIGHT 768
#define MAX_WATERMARK_SIZE 100
#define PIXEL_VALUE_RANGE 256

typedef struct {
    int x, y;
} Point;

typedef struct {
    int r, g, b;
} Pixel;

void generateWatermark(Pixel watermark[MAX_WATERMARK_SIZE], int watermarkSize) {
    srand(time(NULL));
    for (int i = 0; i < watermarkSize; i++) {
        watermark[i].r = rand() % PIXEL_VALUE_RANGE;
        watermark[i].g = rand() % PIXEL_VALUE_RANGE;
        watermark[i].b = rand() % PIXEL_VALUE_RANGE;
    }
}

void embedWatermark(Pixel image[WIDTH][HEIGHT], Pixel watermark[MAX_WATERMARK_SIZE], int watermarkSize, int strength) {
    for (int i = 0; i < watermarkSize; i++) {
        Point location = {rand() % WIDTH, rand() % HEIGHT};
        image[location.x][location.y].r += (watermark[i].r - image[location.x][location.y].r) * strength;
        image[location.x][location.y].g += (watermark[i].g - image[location.x][location.y].g) * strength;
        image[location.x][location.y].b += (watermark[i].b - image[location.x][location.y].b) * strength;
    }
}

void detectWatermark(Pixel image[WIDTH][HEIGHT], Pixel watermark[MAX_WATERMARK_SIZE], int watermarkSize) {
    for (int i = 0; i < watermarkSize; i++) {
        int sumR = 0, sumG = 0, sumB = 0;
        for (int j = 0; j < WIDTH; j++) {
            for (int k = 0; k < HEIGHT; k++) {
                sumR += image[j][k].r - watermark[i].r;
                sumG += image[j][k].g - watermark[i].g;
                sumB += image[j][k].b - watermark[i].b;
            }
        }
        if (sumR > 0 && sumG > 0 && sumB > 0) {
            printf("Watermark detected at (%d, %d)\n", i % WIDTH, i / WIDTH);
        }
    }
}

int main() {
    Pixel image[WIDTH][HEIGHT], watermark[MAX_WATERMARK_SIZE];
    generateWatermark(watermark, 10);
    embedWatermark(image, watermark, 10, 50);
    detectWatermark(image, watermark, 10);
    return 0;
}