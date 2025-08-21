//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_WIDTH 1024
#define MAX_HEIGHT 1024

typedef struct {
    int width;
    int height;
    unsigned char *data;
} image_t;

void image_flip(image_t *img) {
    int i, j, k;
    unsigned char *row;
    for (i = 0; i < img->height / 2; i++) {
        row = img->data + i * img->width;
        for (j = 0; j < img->width / 2; j++) {
            k = row[j];
            row[j] = row[img->width - 1 - j];
            row[img->width - 1 - j] = k;
        }
    }
}

void image_brightness(image_t *img, int delta) {
    int i, j, k;
    for (i = 0; i < img->height; i++) {
        for (j = 0; j < img->width; j++) {
            k = img->data[i * img->width + j] + delta;
            if (k < 0) {
                k = 0;
            } else if (k > 255) {
                k = 255;
            }
            img->data[i * img->width + j] = k;
        }
    }
}

void image_contrast(image_t *img, int delta) {
    int i, j, k;
    for (i = 0; i < img->height; i++) {
        for (j = 0; j < img->width; j++) {
            k = img->data[i * img->width + j];
            if (k + delta < 0) {
                k = 0;
            } else if (k + delta > 255) {
                k = 255;
            }
            img->data[i * img->width + j] = k;
        }
    }
}

int main() {
    image_t img;
    img.width = 320;
    img.height = 240;
    img.data = (unsigned char *)malloc(img.width * img.height * sizeof(unsigned char));
    if (!img.data) {
        printf("Error allocating memory.\n");
        return 1;
    }
    memset(img.data, 0, img.width * img.height * sizeof(unsigned char));
    image_flip(&img);
    image_brightness(&img, 50);
    image_contrast(&img, 25);
    free(img.data);
    return 0;
}