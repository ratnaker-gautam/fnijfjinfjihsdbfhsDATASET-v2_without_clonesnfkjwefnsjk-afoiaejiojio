//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 512
#define HEIGHT 512

unsigned char image[WIDTH][HEIGHT];

void flip_image(int x, int y, int width, int height) {
    if (x >= width || y >= height) {
        return;
    }

    unsigned char temp = image[x][y];
    image[x][y] = image[width - x - 1][height - y - 1];
    image[width - x - 1][height - y - 1] = temp;

    flip_image(x + 1, y, width, height);
    flip_image(x, y + 1, width, height);
}

void change_brightness(int x, int y, int width, int height, float brightness) {
    if (x >= width || y >= height) {
        return;
    }

    image[x][y] = (unsigned char) (image[x][y] * brightness);

    change_brightness(x + 1, y, width, height, brightness);
    change_brightness(x, y + 1, width, height, brightness);
}

void change_contrast(int x, int y, int width, int height, float contrast) {
    if (x >= width || y >= height) {
        return;
    }

    image[x][y] = (unsigned char) ((image[x][y] - 128) * contrast + 128);

    change_contrast(x + 1, y, width, height, contrast);
    change_contrast(x, y + 1, width, height, contrast);
}

int main() {
    FILE *fp = fopen("image.raw", "rb");
    if (fp == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    fread(image, sizeof(image), 1, fp);
    fclose(fp);

    flip_image(0, 0, WIDTH, HEIGHT);
    change_brightness(0, 0, WIDTH, HEIGHT, 1.2);
    change_contrast(0, 0, WIDTH, HEIGHT, 1.5);

    fp = fopen("output.raw", "wb");
    if (fp == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    fwrite(image, sizeof(image), 1, fp);
    fclose(fp);

    return EXIT_SUCCESS;
}