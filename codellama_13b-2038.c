//Code Llama-13B DATASET v1.0 Category: Image Editor ; Style: scientific
/*
 * Image Editor
 *
 * A simple image editor program written in C.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>

#define MAX_WIDTH 1024
#define MAX_HEIGHT 1024
#define MAX_SIZE (MAX_WIDTH * MAX_HEIGHT)

typedef struct {
    unsigned char r, g, b;
} Pixel;

typedef struct {
    Pixel data[MAX_SIZE];
    int width, height;
} Image;

void loadImage(Image *img, const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        fprintf(stderr, "Error: could not open file %s\n", filename);
        exit(1);
    }
    fread(img->data, sizeof(Pixel), MAX_SIZE, fp);
    fclose(fp);
}

void saveImage(Image *img, const char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        fprintf(stderr, "Error: could not open file %s\n", filename);
        exit(1);
    }
    fwrite(img->data, sizeof(Pixel), MAX_SIZE, fp);
    fclose(fp);
}

void rotateImage(Image *img, double angle) {
    int x, y, cx, cy;
    double sin_a, cos_a;
    Pixel pixel;

    sin_a = sin(angle);
    cos_a = cos(angle);

    for (y = 0; y < img->height; y++) {
        for (x = 0; x < img->width; x++) {
            cx = cos_a * (x - img->width / 2) - sin_a * (y - img->height / 2) + img->width / 2;
            cy = sin_a * (x - img->width / 2) + cos_a * (y - img->height / 2) + img->height / 2;
            pixel = img->data[cx + cy * img->width];
            img->data[x + y * img->width] = pixel;
        }
    }
}

void flipImage(Image *img, int axis) {
    int x, y, i, j;

    if (axis == 0) {
        for (y = 0; y < img->height; y++) {
            for (x = 0; x < img->width / 2; x++) {
                i = x + y * img->width;
                j = (img->width - x - 1) + y * img->width;
                Pixel pixel = img->data[i];
                img->data[i] = img->data[j];
                img->data[j] = pixel;
            }
        }
    } else if (axis == 1) {
        for (x = 0; x < img->width; x++) {
            for (y = 0; y < img->height / 2; y++) {
                i = x + y * img->width;
                j = x + (img->height - y - 1) * img->width;
                Pixel pixel = img->data[i];
                img->data[i] = img->data[j];
                img->data[j] = pixel;
            }
        }
    }
}

void scaleImage(Image *img, double scale) {
    int x, y, cx, cy;
    Pixel pixel;

    for (y = 0; y < img->height; y++) {
        for (x = 0; x < img->width; x++) {
            cx = (int)(x * scale);
            cy = (int)(y * scale);
            pixel = img->data[cx + cy * img->width];
            img->data[x + y * img->width] = pixel;
        }
    }
}

void main() {
    Image img;
    loadImage(&img, "image.jpg");
    rotateImage(&img, 45);
    flipImage(&img, 0);
    scaleImage(&img, 0.5);
    saveImage(&img, "output.jpg");
    return 0;
}