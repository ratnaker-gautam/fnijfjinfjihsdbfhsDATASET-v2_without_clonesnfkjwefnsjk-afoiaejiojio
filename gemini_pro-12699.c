//GEMINI-pro DATASET v1.0 Category: Image Editor ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH  800
#define HEIGHT 600

typedef struct {
    unsigned char r, g, b;
} pixel;

pixel image[WIDTH][HEIGHT];

void load_image(char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        perror("Error opening file");
        exit(1);
    }

    fread(image, sizeof(pixel), WIDTH * HEIGHT, fp);
    fclose(fp);
}

void save_image(char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        perror("Error opening file");
        exit(1);
    }

    fwrite(image, sizeof(pixel), WIDTH * HEIGHT, fp);
    fclose(fp);
}

void invert_colors() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            image[i][j].r = 255 - image[i][j].r;
            image[i][j].g = 255 - image[i][j].g;
            image[i][j].b = 255 - image[i][j].b;
        }
    }
}

void grayscale() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            unsigned char gray = (image[i][j].r + image[i][j].g + image[i][j].b) / 3;
            image[i][j].r = gray;
            image[i][j].g = gray;
            image[i][j].b = gray;
        }
    }
}

void blur() {
    pixel blurred[WIDTH][HEIGHT];

    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            unsigned char r = 0, g = 0, b = 0;
            int count = 0;

            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (i + k >= 0 && i + k < WIDTH && j + l >= 0 && j + l < HEIGHT) {
                        r += image[i + k][j + l].r;
                        g += image[i + k][j + l].g;
                        b += image[i + k][j + l].b;
                        count++;
                    }
                }
            }

            blurred[i][j].r = r / count;
            blurred[i][j].g = g / count;
            blurred[i][j].b = b / count;
        }
    }

    memcpy(image, blurred, sizeof(pixel) * WIDTH * HEIGHT);
}

void sharpen() {
    pixel sharpened[WIDTH][HEIGHT];

    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            int r = 0, g = 0, b = 0;

            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (i + k >= 0 && i + k < WIDTH && j + l >= 0 && j + l < HEIGHT) {
                        r += image[i + k][j + l].r * ((k == 0 && l == 0) ? 2 : -1);
                        g += image[i + k][j + l].g * ((k == 0 && l == 0) ? 2 : -1);
                        b += image[i + k][j + l].b * ((k == 0 && l == 0) ? 2 : -1);
                    }
                }
            }

            sharpened[i][j].r = (r + 255) / 2;
            sharpened[i][j].g = (g + 255) / 2;
            sharpened[i][j].b = (b + 255) / 2;
        }
    }

    memcpy(image, sharpened, sizeof(pixel) * WIDTH * HEIGHT);
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <image file>\n", argv[0]);
        return 1;
    }

    load_image(argv[1]);

    invert_colors();
    grayscale();
    blur();
    sharpen();

    save_image("edited.bmp");

    return 0;
}