//Falcon-180B DATASET v1.0 Category: Image Editor ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <limits.h>
#include <ctype.h>
#include <stdbool.h>
#include <stdint.h>
#include <inttypes.h>
#include <assert.h>
#include <errno.h>
#include <float.h>
#include <complex.h>
#include <tgmath.h>

#define PI 3.14159265358979323846
#define MAX_WIDTH 1000
#define MAX_HEIGHT 1000
#define MAX_COLOR 255

typedef struct {
    int width;
    int height;
    int *data;
} Image;

Image *createImage(int width, int height) {
    Image *img = (Image *)malloc(sizeof(Image));
    img->width = width;
    img->height = height;
    img->data = (int *)malloc(sizeof(int) * width * height);
    return img;
}

void destroyImage(Image *img) {
    free(img->data);
    free(img);
}

void setPixel(Image *img, int x, int y, int value) {
    if (x >= 0 && x < img->width && y >= 0 && y < img->height) {
        img->data[y * img->width + x] = value;
    }
}

int getPixel(Image *img, int x, int y) {
    if (x >= 0 && x < img->width && y >= 0 && y < img->height) {
        return img->data[y * img->width + x];
    }
    return -1;
}

void printImage(Image *img) {
    for (int y = 0; y < img->height; y++) {
        for (int x = 0; x < img->width; x++) {
            printf("%d ", getPixel(img, x, y));
        }
        printf("\n");
    }
}

int main() {
    Image *img = createImage(MAX_WIDTH, MAX_HEIGHT);
    setPixel(img, 0, 0, 255);
    setPixel(img, MAX_WIDTH - 1, 0, 0);
    setPixel(img, 0, MAX_HEIGHT - 1, 0);
    setPixel(img, MAX_WIDTH - 1, MAX_HEIGHT - 1, 255);
    printImage(img);
    destroyImage(img);
    return 0;
}