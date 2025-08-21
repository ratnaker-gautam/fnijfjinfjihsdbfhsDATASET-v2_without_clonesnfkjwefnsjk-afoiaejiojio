//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 256
#define HEIGHT 256

int main() {
    int image[WIDTH][HEIGHT];
    int flipped_image[WIDTH][HEIGHT];
    int brightness_image[WIDTH][HEIGHT];
    int contrast_image[WIDTH][HEIGHT];

    // Load image data from file
    FILE *fp = fopen("image.bin", "rb");
    if (fp == NULL) {
        printf("Error loading image data.\n");
        return 1;
    }

    fread(image, sizeof(int), WIDTH * HEIGHT, fp);
    fclose(fp);

    // Flip image
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            flipped_image[i][j] = image[HEIGHT - i - 1][j];
        }
    }

    // Adjust brightness
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int brightness = image[i][j] + 50;
            if (brightness > 255) {
                brightness = 255;
            }
            brightness_image[i][j] = brightness;
        }
    }

    // Adjust contrast
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int contrast = (brightness_image[i][j] - 128) * 2;
            if (contrast < 0) {
                contrast = 0;
            }
            contrast_image[i][j] = contrast;
        }
    }

    // Save flipped, adjusted images to files
    FILE *fp_flipped = fopen("flipped_image.bin", "wb");
    if (fp_flipped == NULL) {
        printf("Error saving flipped image data.\n");
        return 1;
    }

    fwrite(flipped_image, sizeof(int), WIDTH * HEIGHT, fp_flipped);
    fclose(fp_flipped);

    FILE *fp_brightness = fopen("brightness_image.bin", "wb");
    if (fp_brightness == NULL) {
        printf("Error saving brightness image data.\n");
        return 1;
    }

    fwrite(brightness_image, sizeof(int), WIDTH * HEIGHT, fp_brightness);
    fclose(fp_brightness);

    FILE *fp_contrast = fopen("contrast_image.bin", "wb");
    if (fp_contrast == NULL) {
        printf("Error saving contrast image data.\n");
        return 1;
    }

    fwrite(contrast_image, sizeof(int), WIDTH * HEIGHT, fp_contrast);
    fclose(fp_contrast);

    return 0;
}