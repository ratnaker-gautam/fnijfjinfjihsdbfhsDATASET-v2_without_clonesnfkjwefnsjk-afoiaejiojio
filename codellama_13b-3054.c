//Code Llama-13B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_WIDTH 1000
#define MAX_HEIGHT 1000

typedef struct {
    unsigned char r;
    unsigned char g;
    unsigned char b;
} pixel_t;

void flip_image(pixel_t* image, int width, int height) {
    int i, j;
    pixel_t temp;

    for (i = 0; i < height; i++) {
        for (j = 0; j < width / 2; j++) {
            temp = image[i * width + j];
            image[i * width + j] = image[i * width + width - 1 - j];
            image[i * width + width - 1 - j] = temp;
        }
    }
}

void adjust_brightness(pixel_t* image, int width, int height, int amount) {
    int i, j;

    for (i = 0; i < height; i++) {
        for (j = 0; j < width; j++) {
            image[i * width + j].r += amount;
            image[i * width + j].g += amount;
            image[i * width + j].b += amount;
        }
    }
}

void adjust_contrast(pixel_t* image, int width, int height, float factor) {
    int i, j;
    float contrast_factor = (259 * (factor + 255)) / (255 * (259 - factor));

    for (i = 0; i < height; i++) {
        for (j = 0; j < width; j++) {
            image[i * width + j].r = (int)((image[i * width + j].r - 128) * contrast_factor + 128);
            image[i * width + j].g = (int)((image[i * width + j].g - 128) * contrast_factor + 128);
            image[i * width + j].b = (int)((image[i * width + j].b - 128) * contrast_factor + 128);
        }
    }
}

int main() {
    pixel_t image[MAX_WIDTH * MAX_HEIGHT];
    int width = 500, height = 500;

    // Flip image
    flip_image(image, width, height);

    // Adjust brightness
    adjust_brightness(image, width, height, 50);

    // Adjust contrast
    adjust_contrast(image, width, height, 0.5);

    return 0;
}