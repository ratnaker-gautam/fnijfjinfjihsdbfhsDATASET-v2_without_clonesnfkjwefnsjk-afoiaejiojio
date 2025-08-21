//Code Llama-13B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <stdint.h>

#define IMAGE_WIDTH 512
#define IMAGE_HEIGHT 512

typedef struct {
    uint8_t r;
    uint8_t g;
    uint8_t b;
} Pixel;

void flip_image(Pixel *image, int width, int height) {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width / 2; x++) {
            Pixel temp = image[y * width + x];
            image[y * width + x] = image[y * width + width - x - 1];
            image[y * width + width - x - 1] = temp;
        }
    }
}

void adjust_brightness(Pixel *image, int width, int height, int brightness) {
    for (int i = 0; i < width * height; i++) {
        image[i].r += brightness;
        image[i].g += brightness;
        image[i].b += brightness;
    }
}

void adjust_contrast(Pixel *image, int width, int height, int contrast) {
    for (int i = 0; i < width * height; i++) {
        image[i].r = (image[i].r - 128) * contrast + 128;
        image[i].g = (image[i].g - 128) * contrast + 128;
        image[i].b = (image[i].b - 128) * contrast + 128;
    }
}

int main() {
    Pixel image[IMAGE_WIDTH * IMAGE_HEIGHT];
    // Initialize image with random pixels
    for (int i = 0; i < IMAGE_WIDTH * IMAGE_HEIGHT; i++) {
        image[i].r = rand() % 256;
        image[i].g = rand() % 256;
        image[i].b = rand() % 256;
    }

    // Flip image
    flip_image(image, IMAGE_WIDTH, IMAGE_HEIGHT);

    // Adjust brightness
    adjust_brightness(image, IMAGE_WIDTH, IMAGE_HEIGHT, 100);

    // Adjust contrast
    adjust_contrast(image, IMAGE_WIDTH, IMAGE_HEIGHT, 200);

    // Save image to file
    FILE *fp = fopen("output.ppm", "wb");
    fprintf(fp, "P6\n%d %d\n255\n", IMAGE_WIDTH, IMAGE_HEIGHT);
    for (int i = 0; i < IMAGE_WIDTH * IMAGE_HEIGHT; i++) {
        fputc(image[i].r, fp);
        fputc(image[i].g, fp);
        fputc(image[i].b, fp);
    }
    fclose(fp);

    return 0;
}