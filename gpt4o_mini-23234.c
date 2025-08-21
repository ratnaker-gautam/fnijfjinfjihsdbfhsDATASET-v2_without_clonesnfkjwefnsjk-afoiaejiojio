//GPT-4o-mini DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define WIDTH 10
#define HEIGHT 10

typedef struct {
    uint8_t r, g, b;
} Pixel;

typedef struct {
    Pixel pixels[HEIGHT][WIDTH];
} Image;

void flipImage(Image *img) {
    Image flipped;
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            flipped.pixels[i][j] = img->pixels[i][WIDTH - 1 - j];
        }
    }
    memcpy(img->pixels, flipped.pixels, sizeof(flipped.pixels));
}

void changeBrightness(Image *img, int value) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            img->pixels[i][j].r = (uint8_t)(img->pixels[i][j].r + value);
            img->pixels[i][j].g = (uint8_t)(img->pixels[i][j].g + value);
            img->pixels[i][j].b = (uint8_t)(img->pixels[i][j].b + value);
        }
    }
}

void changeContrast(Image *img, float factor) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            img->pixels[i][j].r = (uint8_t) fmin(fmax(0, (factor * (img->pixels[i][j].r - 128) + 128)), 255);
            img->pixels[i][j].g = (uint8_t) fmin(fmax(0, (factor * (img->pixels[i][j].g - 128) + 128)), 255);
            img->pixels[i][j].b = (uint8_t) fmin(fmax(0, (factor * (img->pixels[i][j].b - 128) + 128)), 255);
        }
    }
}

void printImage(const Image *img) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("(%3d,%3d,%3d) ", img->pixels[i][j].r, img->pixels[i][j].g, img->pixels[i][j].b);
        }
        printf("\n");
    }
}

void initializeImage(Image *img) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            img->pixels[i][j].r = rand() % 256;
            img->pixels[i][j].g = rand() % 256;
            img->pixels[i][j].b = rand() % 256;
        }
    }
}

int main() {
    Image img;

    // Initialize the image with random colors
    initializeImage(&img);
    printf("Original Image:\n");
    printImage(&img);
    
    // Surprise! Let's flip the image
    printf("\nFlipped Image:\n");
    flipImage(&img);
    printImage(&img);

    // Let's change the brightness
    int brightnessChange = 50;
    printf("\nImage with Brightness Change of %d:\n", brightnessChange);
    changeBrightness(&img, brightnessChange);
    printImage(&img);

    // Let's adjust the contrast
    float contrastFactor = 1.5;
    printf("\nImage after Changing Contrast by factor of %.2f:\n", contrastFactor);
    changeContrast(&img, contrastFactor);
    printImage(&img);

    return 0;
}