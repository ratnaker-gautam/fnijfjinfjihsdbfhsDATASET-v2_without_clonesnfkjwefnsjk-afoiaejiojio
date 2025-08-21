//GPT-4o-mini DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: systematic
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 5
#define HEIGHT 5

typedef struct {
    unsigned char pixels[HEIGHT][WIDTH];
} Image;

// Function prototypes
void printImage(const Image *img);
void flipImageVertically(Image *img);
void changeBrightness(Image *img, int value);
void changeContrast(Image *img, float value);

int main() {
    Image img = {{{50, 80, 90, 100, 50},
                  {60, 90, 100, 110, 60},
                  {70, 100, 120, 120, 70},
                  {80, 110, 130, 130, 80},
                  {90, 120, 140, 140, 90}}};

    printf("Original Image:\n");
    printImage(&img);

    flipImageVertically(&img);
    printf("\nFlipped Image:\n");
    printImage(&img);

    changeBrightness(&img, 20);
    printf("\nImage after Brightness Adjustment (+20):\n");
    printImage(&img);

    changeContrast(&img, 1.5);
    printf("\nImage after Contrast Adjustment (x1.5):\n");
    printImage(&img);

    return 0;
}

void printImage(const Image *img) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            printf("%3d ", img->pixels[i][j]);
        }
        printf("\n");
    }
}

void flipImageVertically(Image *img) {
    for (int i = 0; i < HEIGHT / 2; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            unsigned char temp = img->pixels[i][j];
            img->pixels[i][j] = img->pixels[HEIGHT - 1 - i][j];
            img->pixels[HEIGHT - 1 - i][j] = temp;
        }
    }
}

void changeBrightness(Image *img, int value) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            int newPixel = img->pixels[i][j] + value;
            img->pixels[i][j] = (newPixel < 0) ? 0 : (newPixel > 255) ? 255 : newPixel;
        }
    }
}

void changeContrast(Image *img, float value) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            int newPixel = (int)((img->pixels[i][j] - 128) * value + 128);
            img->pixels[i][j] = (newPixel < 0) ? 0 : (newPixel > 255) ? 255 : newPixel;
        }
    }
}