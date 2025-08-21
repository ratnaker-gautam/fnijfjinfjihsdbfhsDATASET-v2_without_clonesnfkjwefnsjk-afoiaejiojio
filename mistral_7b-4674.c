//MISTRAL-7B DATASET v1.0 Category: Digital Watermarking ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define WIDTH 512
#define HEIGHT 512
#define BITS_PER_PIXEL 8

typedef unsigned char pixel;
typedef struct image {
    pixel data[WIDTH][HEIGHT];
} image;

void write_watermark(image *image, const char *watermark, int x, int y) {
    int len = strlen(watermark);
    float scale = 0.2;

    for (int i = 0; i < len; ++i) {
        float x0 = x + i;
        float y0 = y;
        pixel c = watermark[i];

        x0 += (float) (i / 2) * scale;
        x0 *= scale;
        y0 *= scale;

        for (int j = 0; j < 8; ++j) {
            int xi = (int) round(x0 + j - 0.5);
            int yi = (int) round(y0 - (j / 2) + 0.5);

            if (xi >= 0 && xi < WIDTH && yi >= 0 && yi < HEIGHT) {
                image->data[xi][yi] += c * 32;
            }
        }
    }
}

void load_image(image *image, const char *filename) {
    FILE *fp = fopen(filename, "rb");

    if (fp == NULL) {
        fprintf(stderr, "Failed to open file: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    fread(image->data, sizeof(pixel), WIDTH * HEIGHT, fp);
    fclose(fp);
}

void save_image(const image *image, const char *filename) {
    FILE *fp = fopen(filename, "wb");

    if (fp == NULL) {
        fprintf(stderr, "Failed to open file: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    fwrite(image->data, sizeof(pixel), WIDTH * HEIGHT, fp);
    fclose(fp);
}

int main() {
    char watermark[] = "MERLIN";
    char input_filename[] = "input.pgm";
    char output_filename[] = "output.pgm";

    image image;

    load_image(&image, input_filename);
    write_watermark(&image, watermark, 10, 10);
    save_image(&image, output_filename);

    return 0;
}