//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 512
#define HEIGHT 512

unsigned char image[WIDTH][HEIGHT];
unsigned char watermark[WIDTH][HEIGHT];

void read_image(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        perror("Error opening image file");
        exit(EXIT_FAILURE);
    }

    fread(image, sizeof(unsigned char), WIDTH * HEIGHT, fp);
    fclose(fp);
}

void read_watermark(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        perror("Error opening watermark file");
        exit(EXIT_FAILURE);
    }

    fread(watermark, sizeof(unsigned char), WIDTH * HEIGHT, fp);
    fclose(fp);
}

void embed_watermark() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            image[i][j] = (image[i][j] + watermark[i][j]) / 2;
        }
    }
}

void extract_watermark() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            watermark[i][j] = image[i][j] - (image[i][j] / 2);
        }
    }
}

void save_image(const char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        perror("Error opening image file");
        exit(EXIT_FAILURE);
    }

    fwrite(image, sizeof(unsigned char), WIDTH * HEIGHT, fp);
    fclose(fp);
}

void save_watermark(const char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        perror("Error opening watermark file");
        exit(EXIT_FAILURE);
    }

    fwrite(watermark, sizeof(unsigned char), WIDTH * HEIGHT, fp);
    fclose(fp);
}

int main(int argc, char **argv) {
    if (argc != 5) {
        fprintf(stderr, "Usage: %s image.bmp watermark.bmp watermarked.bmp extracted.bmp\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    read_image(argv[1]);
    read_watermark(argv[2]);
    embed_watermark();
    save_image(argv[3]);
    extract_watermark();
    save_watermark(argv[4]);

    return EXIT_SUCCESS;
}