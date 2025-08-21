//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define WIDTH 512
#define HEIGHT 512

typedef struct {
    unsigned char r, g, b;
} pixel;

pixel image[WIDTH][HEIGHT];

void readImage(char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        perror("Error opening file");
        exit(1);
    }

    fread(image, sizeof(pixel), WIDTH * HEIGHT, fp);
    fclose(fp);
}

void writeImage(char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        perror("Error opening file");
        exit(1);
    }

    fwrite(image, sizeof(pixel), WIDTH * HEIGHT, fp);
    fclose(fp);
}

void flipImage() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT / 2; j++) {
            pixel temp = image[i][j];
            image[i][j] = image[i][HEIGHT - j - 1];
            image[i][HEIGHT - j - 1] = temp;
        }
    }
}

void changeBrightness(int value) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            image[i][j].r = image[i][j].r + value;
            image[i][j].g = image[i][j].g + value;
            image[i][j].b = image[i][j].b + value;
        }
    }
}

void changeContrast(int value) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            image[i][j].r = image[i][j].r * value;
            image[i][j].g = image[i][j].g * value;
            image[i][j].b = image[i][j].b * value;
        }
    }
}

int main(int argc, char **argv) {
    if (argc != 3) {
        printf("Usage: %s <input image> <output image>\n", argv[0]);
        exit(1);
    }

    readImage(argv[1]);

    flipImage();
    changeBrightness(50);
    changeContrast(1.2);

    writeImage(argv[2]);

    return 0;
}