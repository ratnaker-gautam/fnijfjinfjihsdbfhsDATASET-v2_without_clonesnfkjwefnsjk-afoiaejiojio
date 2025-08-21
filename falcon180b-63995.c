//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 256
#define HEIGHT 256

int main() {
    int image[WIDTH][HEIGHT];
    int flipped_image[WIDTH][HEIGHT];
    int brightness = 0;
    int contrast = 0;

    // Read image from file
    FILE *fp = fopen("image.bmp", "rb");
    if (fp == NULL) {
        printf("Error: Could not open image file.\n");
        exit(1);
    }
    fread(image, sizeof(int), WIDTH * HEIGHT, fp);
    fclose(fp);

    // Flip image
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            flipped_image[i][j] = image[(WIDTH - i - 1)][j];
        }
    }

    // Adjust brightness and contrast
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            int value = flipped_image[i][j];
            value += brightness;
            value = (value * contrast) / 255;
            if (value < 0) {
                value = 0;
            } else if (value > 255) {
                value = 255;
            }
            flipped_image[i][j] = value;
        }
    }

    // Write flipped image to file
    fp = fopen("flipped_image.bmp", "wb");
    if (fp == NULL) {
        printf("Error: Could not create image file.\n");
        exit(1);
    }
    fwrite(flipped_image, sizeof(int), WIDTH * HEIGHT, fp);
    fclose(fp);

    printf("Image flipped, brightness and contrast adjusted.\n");
    return 0;
}