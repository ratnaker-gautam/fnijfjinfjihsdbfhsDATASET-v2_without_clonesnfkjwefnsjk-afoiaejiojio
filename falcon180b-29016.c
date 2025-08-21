//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <time.h>
#include <assert.h>

#define WATERMARK_SIZE 16
#define IMAGE_SIZE 512
#define MAX_VALUE 256

typedef unsigned char byte;

void create_watermark(byte *watermark, int watermark_size) {
    srand(time(NULL));
    for (int i = 0; i < watermark_size; i++) {
        watermark[i] = rand() % MAX_VALUE;
    }
}

void apply_watermark(byte *image, byte *watermark, int image_size, int watermark_size) {
    for (int i = 0; i < image_size; i++) {
        image[i] = image[i] + watermark[i % watermark_size];
    }
}

void detect_watermark(byte *image, byte *watermark, int image_size, int watermark_size) {
    int sum = 0;
    for (int i = 0; i < image_size; i++) {
        sum += image[i] - watermark[i % watermark_size];
    }
    if (sum == 0) {
        printf("Watermark detected!\n");
    } else {
        printf("Watermark not detected.\n");
    }
}

int main() {
    byte watermark[WATERMARK_SIZE];
    create_watermark(watermark, WATERMARK_SIZE);

    byte image[IMAGE_SIZE];
    for (int i = 0; i < IMAGE_SIZE; i++) {
        image[i] = rand() % MAX_VALUE;
    }

    apply_watermark(image, watermark, IMAGE_SIZE, WATERMARK_SIZE);

    detect_watermark(image, watermark, IMAGE_SIZE, WATERMARK_SIZE);

    return 0;
}