//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define LENGTH 512
#define WIDTH 512
#define BITS_PER_PIXEL 8
#define IMAGE_SIZE (LENGTH * WIDTH)

void read_image(unsigned char *image, const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        printf("Error opening file: %s\n", filename);
        exit(1);
    }
    fread(image, IMAGE_SIZE, 1, fp);
    fclose(fp);
}

void write_image(const char *filename, unsigned char *image) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        printf("Error opening file: %s\n", filename);
        exit(1);
    }
    fwrite(image, IMAGE_SIZE, 1, fp);
    fclose(fp);
}

void add_watermark(unsigned char *image, unsigned char *watermark, int strength) {
    int i, j, k, l;
    int alpha;
    for (i = 0; i < LENGTH; i++) {
        for (j = 0; j < WIDTH; j++) {
            alpha = (int) (255.0 * strength / 100.0);
            for (k = 0; k < BITS_PER_PIXEL; k++) {
                l = ((i * WIDTH + j) * BITS_PER_PIXEL + k) * 3;
                if (image[l] > watermark[k]) {
                    image[l] -= alpha;
                } else {
                    image[l] += alpha;
                }
            }
        }
    }
}

int main() {
    unsigned char image[IMAGE_SIZE];
    unsigned char watermark[IMAGE_SIZE];
    read_image(image, "image.bmp");
    read_image(watermark, "watermark.bmp");
    add_watermark(image, watermark, 50);
    write_image("watermarked_image.bmp", image);
    return 0;
}