//GEMINI-pro DATASET v1.0 Category: Image Editor ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define WIDTH 512
#define HEIGHT 512

typedef struct Pixel {
    unsigned char r;
    unsigned char g;
    unsigned char b;
} Pixel;

Pixel image[WIDTH][HEIGHT];
Pixel temp[WIDTH][HEIGHT];

void load_image(char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        printf("Error: unable to open file %s\n", filename);
        exit(1);
    }

    fread(image, sizeof(Pixel), WIDTH * HEIGHT, file);
    fclose(file);
}

void save_image(char *filename) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        printf("Error: unable to open file %s\n", filename);
        exit(1);
    }

    fwrite(image, sizeof(Pixel), WIDTH * HEIGHT, file);
    fclose(file);
}

void invert_image() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            image[y][x].r = 255 - image[y][x].r;
            image[y][x].g = 255 - image[y][x].g;
            image[y][x].b = 255 - image[y][x].b;
        }
    }
}

void grayscale_image() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int gray = (image[y][x].r + image[y][x].g + image[y][x].b) / 3;
            image[y][x].r = gray;
            image[y][x].g = gray;
            image[y][x].b = gray;
        }
    }
}

void blur_image() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int blur = 0;
            for (int i = -1; i <= 1; i++) {
                for (int j = -1; j <= 1; j++) {
                    if (x + i >= 0 && x + i < WIDTH && y + j >= 0 && y + j < HEIGHT) {
                        blur += image[y + j][x + i].r;
                        blur += image[y + j][x + i].g;
                        blur += image[y + j][x + i].b;
                    }
                }
            }
            temp[y][x].r = blur / 9;
            temp[y][x].g = blur / 9;
            temp[y][x].b = blur / 9;
        }
    }

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            image[y][x] = temp[y][x];
        }
    }
}

void sharpen_image() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int sharp = 5 * image[y][x].r;
            for (int i = -1; i <= 1; i++) {
                for (int j = -1; j <= 1; j++) {
                    if (x + i >= 0 && x + i < WIDTH && y + j >= 0 && y + j < HEIGHT) {
                        sharp -= image[y + j][x + i].r;
                    }
                }
            }
            temp[y][x].r = sharp;
            temp[y][x].g = sharp;
            temp[y][x].b = sharp;
        }
    }

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            image[y][x] = temp[y][x];
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s <input image> <output image>\n", argv[0]);
        return 1;
    }

    load_image(argv[1]);

    invert_image();
    grayscale_image();
    blur_image();
    sharpen_image();

    save_image(argv[2]);

    return 0;
}