//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include <string.h>

#define WATERMARK_SIZE 32
#define IMAGE_SIZE 512
#define BLOCK_SIZE 8
#define THRESHOLD 127

typedef struct {
    char watermark[WATERMARK_SIZE];
    int strength;
} Watermark;

typedef struct {
    char data[IMAGE_SIZE];
} Image;

void init_watermark(Watermark *watermark) {
    strcpy(watermark->watermark, "My Watermark");
    watermark->strength = 50;
}

void init_image(Image *image) {
    memset(image->data, 0, IMAGE_SIZE);
}

void add_watermark(Image *image, Watermark *watermark) {
    int i, j;
    char *p = image->data;
    char *q = watermark->watermark;
    int strength = watermark->strength;

    for (i = 0; i < IMAGE_SIZE; i += WATERMARK_SIZE) {
        for (j = 0; j < WATERMARK_SIZE; j++) {
            int x = i + j;
            int y = 0;
            int k;

            if (x >= IMAGE_SIZE) {
                break;
            }

            if (q[j] == '1') {
                p[x] += strength;
            } else {
                p[x] -= strength;
            }
        }
    }
}

void save_image(Image *image, char *filename) {
    FILE *fp;

    fp = fopen(filename, "wb");
    if (fp == NULL) {
        printf("Error: Cannot open file %s\n", filename);
        exit(1);
    }

    fwrite(image->data, IMAGE_SIZE, 1, fp);
    fclose(fp);
}

int main(int argc, char *argv[]) {
    Watermark watermark;
    Image image;

    if (argc!= 3) {
        printf("Usage: %s <watermark_file> <image_file>\n", argv[0]);
        return 1;
    }

    init_watermark(&watermark);
    init_image(&image);

    FILE *fp;
    fp = fopen(argv[1], "rb");
    if (fp == NULL) {
        printf("Error: Cannot open file %s\n", argv[1]);
        return 1;
    }

    fread(watermark.watermark, WATERMARK_SIZE, 1, fp);
    fclose(fp);

    add_watermark(&image, &watermark);

    save_image(&image, argv[2]);

    printf("Watermark added successfully!\n");

    return 0;
}