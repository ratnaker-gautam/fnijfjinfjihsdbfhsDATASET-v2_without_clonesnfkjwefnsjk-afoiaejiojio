//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define SIZE 512
#define BLOCK_SIZE 16
#define KEY 0xdeadbeef

typedef struct {
    int x, y;
} Point;

void read_image(char *filename, unsigned char *image) {
    FILE *fp = fopen(filename, "rb");
    fread(image, 1, SIZE * SIZE, fp);
    fclose(fp);
}

void write_image(char *filename, unsigned char *image) {
    FILE *fp = fopen(filename, "wb");
    fwrite(image, 1, SIZE * SIZE, fp);
    fclose(fp);
}

void add_watermark(unsigned char *image, unsigned char *watermark) {
    int i, j, k;
    for (i = 0; i < SIZE; i += BLOCK_SIZE) {
        for (j = 0; j < SIZE; j += BLOCK_SIZE) {
            for (k = 0; k < BLOCK_SIZE; k++) {
                image[(i + k) * SIZE + j + k] ^= watermark[(i / BLOCK_SIZE) * BLOCK_SIZE + (j / BLOCK_SIZE)];
            }
        }
    }
}

void remove_watermark(unsigned char *image, unsigned char *watermark) {
    int i, j, k;
    for (i = 0; i < SIZE; i += BLOCK_SIZE) {
        for (j = 0; j < SIZE; j += BLOCK_SIZE) {
            for (k = 0; k < BLOCK_SIZE; k++) {
                image[(i + k) * SIZE + j + k] ^= watermark[(i / BLOCK_SIZE) * BLOCK_SIZE + (j / BLOCK_SIZE)];
            }
        }
    }
}

int main() {
    unsigned char image[SIZE * SIZE];
    unsigned char watermark[SIZE * SIZE];

    read_image("image.bmp", image);

    // Convert image to grayscale
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            int r = image[(i * SIZE + j) * 3];
            int g = image[(i * SIZE + j) * 3 + 1];
            int b = image[(i * SIZE + j) * 3 + 2];
            int gray = (r + g + b) / 3;
            image[(i * SIZE + j) * 3] = gray;
            image[(i * SIZE + j) * 3 + 1] = gray;
            image[(i * SIZE + j) * 3 + 2] = gray;
        }
    }

    // Add watermark
    add_watermark(image, watermark);

    // Save watermarked image
    write_image("watermarked.bmp", image);

    return 0;
}