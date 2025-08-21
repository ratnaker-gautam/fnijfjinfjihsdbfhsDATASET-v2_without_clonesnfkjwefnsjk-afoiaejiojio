//Code Llama-13B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_WIDTH 1024
#define MAX_HEIGHT 1024

struct pixel {
    unsigned char r;
    unsigned char g;
    unsigned char b;
};

void flip_image(struct pixel *image, int width, int height) {
    int i, j;
    struct pixel temp;

    for (i = 0; i < height; i++) {
        for (j = 0; j < width / 2; j++) {
            temp = image[i * width + j];
            image[i * width + j] = image[i * width + width - j - 1];
            image[i * width + width - j - 1] = temp;
        }
    }
}

void change_brightness(struct pixel *image, int width, int height, int brightness) {
    int i, j;
    for (i = 0; i < height; i++) {
        for (j = 0; j < width; j++) {
            image[i * width + j].r += brightness;
            image[i * width + j].g += brightness;
            image[i * width + j].b += brightness;
        }
    }
}

void change_contrast(struct pixel *image, int width, int height, float contrast) {
    int i, j;
    float factor = (259.0 * (contrast + 255)) / (255.0 * (259.0 - contrast));
    for (i = 0; i < height; i++) {
        for (j = 0; j < width; j++) {
            image[i * width + j].r = (unsigned char)((image[i * width + j].r - 128) * factor + 128);
            image[i * width + j].g = (unsigned char)((image[i * width + j].g - 128) * factor + 128);
            image[i * width + j].b = (unsigned char)((image[i * width + j].b - 128) * factor + 128);
        }
    }
}

int main() {
    struct pixel image[MAX_WIDTH * MAX_HEIGHT];
    int width, height;
    int brightness = 50;
    float contrast = 0.5;

    // Read image from file
    FILE *fp = fopen("image.ppm", "r");
    fscanf(fp, "%*s %d %d", &width, &height);
    fscanf(fp, "%*s");
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            fscanf(fp, "%hhu %hhu %hhu", &image[i * width + j].r, &image[i * width + j].g, &image[i * width + j].b);
        }
    }
    fclose(fp);

    // Flip image
    flip_image(image, width, height);

    // Change brightness
    change_brightness(image, width, height, brightness);

    // Change contrast
    change_contrast(image, width, height, contrast);

    // Save modified image to file
    fp = fopen("modified_image.ppm", "w");
    fprintf(fp, "P6\n%d %d\n255\n", width, height);
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            fprintf(fp, "%hhu %hhu %hhu", image[i * width + j].r, image[i * width + j].g, image[i * width + j].b);
        }
    }
    fclose(fp);

    return 0;
}