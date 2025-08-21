//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 512
#define HEIGHT 512
#define MAX_VALUE 255
#define MIN_VALUE 1
#define BITS_PER_PIXEL 8
#define MAX_PIXEL_VALUE ((1 << BITS_PER_PIXEL) - 1)
#define WATERMARK_SIZE 128
#define WATERMARK_VALUE 50
#define WATERMARK_MASK ((1 << BITS_PER_PIXEL) - 1)
#define WATERMARK_SHIFT (BITS_PER_PIXEL - 1)

int main() {
    int i, j;
    unsigned char image[WIDTH * HEIGHT];
    unsigned char watermark[WATERMARK_SIZE * WATERMARK_SIZE];
    unsigned char *ptr;

    // Generate a random image
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            image[i * HEIGHT + j] = rand() % MAX_VALUE;
        }
    }

    // Generate a random watermark
    for (i = 0; i < WATERMARK_SIZE; i++) {
        for (j = 0; j < WATERMARK_SIZE; j++) {
            watermark[i * WATERMARK_SIZE + j] = rand() % MAX_VALUE;
        }
    }

    // Embed the watermark in the image
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            ptr = &image[(i * WIDTH + j) * BITS_PER_PIXEL];
            for (int k = 0; k < BITS_PER_PIXEL; k++) {
                if ((ptr[k] & 1) == 0) {
                    ptr[k] |= WATERMARK_MASK;
                } else {
                    ptr[k] &= ~WATERMARK_MASK;
                }
            }
        }
    }

    // Save the watermarked image
    FILE *fp = fopen("watermarked.bmp", "wb");
    fwrite(image, sizeof(unsigned char), WIDTH * HEIGHT, fp);
    fclose(fp);

    return 0;
}