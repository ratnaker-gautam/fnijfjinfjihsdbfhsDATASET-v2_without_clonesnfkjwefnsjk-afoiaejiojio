//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 512
#define HEIGHT 512
#define MAX_VALUE 255
#define WATERMARK_VALUE 50
#define NOISE_VALUE 10

int main() {
    int i, j;
    unsigned char image[WIDTH * HEIGHT];
    unsigned char watermark[WIDTH * HEIGHT];
    unsigned char noise[WIDTH * HEIGHT];
    unsigned char result[WIDTH * HEIGHT];

    // Initialize image
    for (i = 0; i < WIDTH * HEIGHT; i++) {
        image[i] = rand() % MAX_VALUE;
    }

    // Initialize watermark
    for (i = 0; i < WIDTH * HEIGHT; i++) {
        watermark[i] = WATERMARK_VALUE;
    }

    // Initialize noise
    for (i = 0; i < WIDTH * HEIGHT; i++) {
        noise[i] = rand() % NOISE_VALUE;
    }

    // Embedding watermark
    for (i = 0; i < WIDTH * HEIGHT; i++) {
        result[i] = image[i] + watermark[i] - noise[i];
    }

    // Saving result image
    FILE *fp = fopen("result.bmp", "wb");
    if (fp == NULL) {
        printf("Error: cannot open file.\n");
        exit(1);
    }

    fwrite(result, sizeof(unsigned char), WIDTH * HEIGHT, fp);

    fclose(fp);

    return 0;
}