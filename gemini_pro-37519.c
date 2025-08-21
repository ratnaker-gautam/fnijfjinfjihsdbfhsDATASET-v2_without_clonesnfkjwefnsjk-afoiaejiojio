//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: complex
#include <stdlib.h>
#include <stdio.h>

#define IMAGE_WIDTH 640
#define IMAGE_HEIGHT 480
#define IMAGE_SIZE (IMAGE_WIDTH * IMAGE_HEIGHT)

typedef struct {
    unsigned char r;
    unsigned char g;
    unsigned char b;
} pixel;

void flip_image(pixel *image, int width, int height) {
    for (int y = 0; y < height / 2; y++) {
        for (int x = 0; x < width; x++) {
            pixel temp = image[y * width + x];
            image[y * width + x] = image[(height - 1 - y) * width + x];
            image[(height - 1 - y) * width + x] = temp;
        }
    }
}

void change_brightness(pixel *image, int width, int height, int brightness) {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            image[y * width + x].r = (int)image[y * width + x].r + brightness;
            image[y * width + x].g = (int)image[y * width + x].g + brightness;
            image[y * width + x].b = (int)image[y * width + x].b + brightness;
            if (image[y * width + x].r > 255) image[y * width + x].r = 255;
            if (image[y * width + x].g > 255) image[y * width + x].g = 255;
            if (image[y * width + x].b > 255) image[y * width + x].b = 255;
        }
    }
}

void change_contrast(pixel *image, int width, int height, int contrast) {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            image[y * width + x].r = (int)((image[y * width + x].r - 128) * contrast + 128);
            image[y * width + x].g = (int)((image[y * width + x].g - 128) * contrast + 128);
            image[y * width + x].b = (int)((image[y * width + x].b - 128) * contrast + 128);
            if (image[y * width + x].r > 255) image[y * width + x].r = 255;
            if (image[y * width + x].g > 255) image[y * width + x].g = 255;
            if (image[y * width + x].b > 255) image[y * width + x].b = 255;
        }
    }
}

int main() {
    pixel image[IMAGE_SIZE];

    // Read image from file
    FILE *fp = fopen("image.bin", "rb");
    if (fp == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }
    fread(image, sizeof(pixel), IMAGE_SIZE, fp);
    fclose(fp);

    // Flip image
    flip_image(image, IMAGE_WIDTH, IMAGE_HEIGHT);

    // Change brightness
    change_brightness(image, IMAGE_WIDTH, IMAGE_HEIGHT, 50);

    // Change contrast
    change_contrast(image, IMAGE_WIDTH, IMAGE_HEIGHT, 15);

    // Write image to file
    fp = fopen("image_edited.bin", "wb");
    if (fp == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }
    fwrite(image, sizeof(pixel), IMAGE_SIZE, fp);
    fclose(fp);

    return EXIT_SUCCESS;
}