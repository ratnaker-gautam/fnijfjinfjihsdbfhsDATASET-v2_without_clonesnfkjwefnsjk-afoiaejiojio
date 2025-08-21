//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define WIDTH 512
#define HEIGHT 512
#define BITS 8
#define MAX_VAL (1 << BITS) - 1
#define WATERMARK_SIZE 64
#define WATERMARK_POS_X (WIDTH - WATERMARK_SIZE) / 2
#define WATERMARK_POS_Y (HEIGHT - WATERMARK_SIZE) / 2

int main() {
    int i, j;
    unsigned char image[WIDTH * HEIGHT];
    unsigned char watermark[WATERMARK_SIZE * WATERMARK_SIZE];
    unsigned char *ptr;
    FILE *fp;

    // Generate the image
    for (i = 0; i < WIDTH * HEIGHT; i++) {
        image[i] = rand() % MAX_VAL;
    }

    // Generate the watermark
    for (i = 0; i < WATERMARK_SIZE; i++) {
        for (j = 0; j < WATERMARK_SIZE; j++) {
            watermark[i * WATERMARK_SIZE + j] = rand() % MAX_VAL;
        }
    }

    // Embed the watermark
    fp = fopen("watermarked.bmp", "wb");
    if (fp == NULL) {
        printf("Error: Could not open output file.\n");
        exit(1);
    }

    fwrite(image, sizeof(unsigned char), WIDTH * HEIGHT, fp);

    // Add the watermark to the bottom right corner
    ptr = image + (HEIGHT - WATERMARK_SIZE) * WIDTH + (WIDTH - WATERMARK_SIZE);
    for (i = 0; i < WATERMARK_SIZE; i++) {
        for (j = 0; j < WATERMARK_SIZE; j++) {
            if (*ptr < *watermark) {
                *ptr = *watermark;
            }
            ptr++;
        }
        ptr += WIDTH - WATERMARK_SIZE;
    }

    fclose(fp);

    printf("Done.\n");

    return 0;
}