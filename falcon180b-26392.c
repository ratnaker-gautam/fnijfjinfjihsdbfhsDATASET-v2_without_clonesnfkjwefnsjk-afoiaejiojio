//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define WIDTH 512
#define HEIGHT 512
#define WATERMARK_WIDTH 128
#define WATERMARK_HEIGHT 128

void read_image(char *filename, unsigned char *image) {
    FILE *fp = fopen(filename, "rb");
    fread(image, 1, WIDTH * HEIGHT * 3, fp);
    fclose(fp);
}

void write_image(char *filename, unsigned char *image) {
    FILE *fp = fopen(filename, "wb");
    fwrite(image, 1, WIDTH * HEIGHT * 3, fp);
    fclose(fp);
}

void add_watermark(unsigned char *image, unsigned char *watermark) {
    int i, j, k;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            for (k = 0; k < 3; k++) {
                image[i * WIDTH * 3 + j * 3 + k] += watermark[i * WATERMARK_WIDTH * 3 + j * 3 + k];
            }
        }
    }
}

void subtract_watermark(unsigned char *image, unsigned char *watermark) {
    int i, j, k;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            for (k = 0; k < 3; k++) {
                image[i * WIDTH * 3 + j * 3 + k] -= watermark[i * WATERMARK_WIDTH * 3 + j * 3 + k];
            }
        }
    }
}

int main() {
    unsigned char image[WIDTH * HEIGHT * 3];
    unsigned char watermark[WATERMARK_WIDTH * WATERMARK_HEIGHT * 3];

    // Read the image
    read_image("input.bmp", image);

    // Generate the watermark
    for (int i = 0; i < WATERMARK_WIDTH; i++) {
        for (int j = 0; j < WATERMARK_HEIGHT; j++) {
            for (int k = 0; k < 3; k++) {
                watermark[i * WATERMARK_WIDTH * 3 + j * 3 + k] = (i + j + k) % 256;
            }
        }
    }

    // Add the watermark to the image
    add_watermark(image, watermark);

    // Save the watermarked image
    write_image("output.bmp", image);

    // Subtract the watermark from the image
    subtract_watermark(image, watermark);

    // Save the original image
    write_image("original.bmp", image);

    return 0;
}