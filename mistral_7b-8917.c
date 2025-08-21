//MISTRAL-7B DATASET v1.0 Category: Digital Watermarking ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>

#define WIDTH 512
#define HEIGHT 512
#define THRESHOLD 128
#define WATERMARK "SECRET"
#define WATERMARK_LENGTH 7

typedef struct {
    unsigned char data[WIDTH][HEIGHT];
    unsigned char mask[WIDTH][HEIGHT];
} image;

void create_mask(image *image) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            image->mask[i][j] = (abs(i % 2 - 0.5) + abs(j % 2 - 0.5) > THRESHOLD) ? 0 : 255;
        }
    }
}

void watermark_image(image *image, char *watermark) {
    int i, j, k;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            k = i + j * WIDTH;
            if (image->mask[i][j] != 0) {
                int index = 0;
                for (int l = 0; l < WATERMARK_LENGTH; l++) {
                    if (WATERMARK[l] == '\0') break;
                    index += pow(2, 7 - l) * (image->data[i][j] & 1);
                    image->data[i][j] = (unsigned char) ((image->data[i][j] >> 1) | ((index + (WATERMARK[l] - '0')) & 1));
                }
            }
        }
    }
}

void save_image(image image, const char *filename) {
    FILE *file = fopen(filename, "wb");
    fwrite(image.data, sizeof(unsigned char), WIDTH * HEIGHT, file);
    fclose(file);
}

int main() {
    image image;
    create_mask(&image);

    FILE *source_image = fopen("input.pgm", "rb");
    if (source_image == NULL) {
        printf("Error: Could not open input image file.\n");
        return 1;
    }

    fread(image.data, sizeof(unsigned char), WIDTH * HEIGHT, source_image);
    fclose(source_image);

    watermark_image(&image, WATERMARK);

    save_image(image, "output.pgm");

    return 0;
}