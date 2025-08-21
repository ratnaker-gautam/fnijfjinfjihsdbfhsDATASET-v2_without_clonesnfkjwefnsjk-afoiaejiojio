//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define WIDTH 512
#define HEIGHT 512

typedef struct {
    int x;
    int y;
} Point;

void init(int *data) {
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        data[i] = rand() % 256;
    }
}

void embed(int *data, int *watermark) {
    int watermark_size = strlen(watermark);
    int watermark_index = 0;
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        if (i % watermark_size == 0) {
            watermark_index = (watermark_index + 1) % watermark_size;
        }
        data[i] ^= watermark[watermark_index];
    }
}

void extract(int *data, int *watermark) {
    int watermark_size = strlen(watermark);
    int watermark_index = 0;
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        if (i % watermark_size == 0) {
            watermark_index = (watermark_index + 1) % watermark_size;
        }
        watermark[watermark_index] ^= data[i];
    }
}

int main() {
    int data[WIDTH * HEIGHT];
    init(data);

    char watermark[] = "This image is copyrighted";
    embed(data, watermark);

    printf("Embedded watermark:\n");
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");

    char extracted_watermark[WIDTH * HEIGHT];
    extract(data, extracted_watermark);

    printf("Extracted watermark:\n");
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        printf("%d ", extracted_watermark[i]);
    }
    printf("\n");

    return 0;
}