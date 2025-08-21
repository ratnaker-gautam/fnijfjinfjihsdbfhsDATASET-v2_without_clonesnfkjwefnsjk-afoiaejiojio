//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 512
#define HEIGHT 512

typedef struct {
    unsigned char r, g, b;
} pixel;

pixel image[WIDTH][HEIGHT];

void readImage(char *filename) {
    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        printf("Error opening file %s\n", filename);
        exit(1);
    }

    fread(image, sizeof(pixel), WIDTH * HEIGHT, file);
    fclose(file);
}

void writeImage(char *filename) {
    FILE *file = fopen(filename, "wb");
    if (file == NULL) {
        printf("Error opening file %s\n", filename);
        exit(1);
    }

    fwrite(image, sizeof(pixel), WIDTH * HEIGHT, file);
    fclose(file);
}

void flipImage() {
    for (int i = 0; i < HEIGHT / 2; i++) {
        for (int j = 0; j < WIDTH; j++) {
            pixel temp = image[i][j];
            image[i][j] = image[HEIGHT - i - 1][j];
            image[HEIGHT - i - 1][j] = temp;
        }
    }
}

void changeBrightness(int value) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j].r += value;
            image[i][j].g += value;
            image[i][j].b += value;
        }
    }
}

void changeContrast(double value) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j].r = (unsigned char) (127 + (image[i][j].r - 127) * value);
            image[i][j].g = (unsigned char) (127 + (image[i][j].g - 127) * value);
            image[i][j].b = (unsigned char) (127 + (image[i][j].b - 127) * value);
        }
    }
}

int main() {
    readImage("input.bmp");

    flipImage();
    changeBrightness(50);
    changeContrast(1.5);

    writeImage("output.bmp");

    return 0;
}