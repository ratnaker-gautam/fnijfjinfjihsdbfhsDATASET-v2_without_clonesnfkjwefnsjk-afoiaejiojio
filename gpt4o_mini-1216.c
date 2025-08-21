//GPT-4o-mini DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define WIDTH 5
#define HEIGHT 5

typedef struct {
    uint8_t r;
    uint8_t g;
    uint8_t b;
} Pixel;

typedef struct {
    Pixel pixels[HEIGHT][WIDTH];
} Image;

// Function prototypes
void flipImage(Image *img);
void changeBrightness(Image *img, int brightness);
void adjustContrast(Image *img, float contrast);
void printImage(const Image *img);

int main() {
    Image img = {
        .pixels = {
            {{255, 0, 0}, {0, 255, 0}, {0, 0, 255}, {0, 0, 0}, {255, 255, 0}},
            {{255, 255, 255}, {128, 128, 128}, {100, 150, 200}, {0, 255, 255}, {255, 0, 255}},
            {{100, 100, 100}, {150, 150, 150}, {200, 200, 200}, {255, 255, 255}, {0, 0, 0}},
            {{50, 50, 50}, {100, 150, 200}, {200, 0, 100}, {0, 100, 200}, {150, 255, 100}},
            {{0, 0, 0}, {255, 255, 255}, {0, 127, 255}, {127, 0, 255}, {255, 127, 0}},
        }
    };

    printf("Original Image:\n");
    printImage(&img);

    flipImage(&img);
    printf("\nFlipped Image:\n");
    printImage(&img);

    changeBrightness(&img, 50);
    printf("\nBrightness Increased Image:\n");
    printImage(&img);

    adjustContrast(&img, 1.5);
    printf("\nContrast Adjusted Image:\n");
    printImage(&img);

    return 0;
}

void flipImage(Image *img) {
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH / 2; j++) {
            Pixel temp = img->pixels[i][j];
            img->pixels[i][j] = img->pixels[i][WIDTH - 1 - j];
            img->pixels[i][WIDTH - 1 - j] = temp;
        }
    }
}

void changeBrightness(Image *img, int brightness) {
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            img->pixels[i][j].r = (img->pixels[i][j].r + brightness > 255) ? 255 : img->pixels[i][j].r + brightness;
            img->pixels[i][j].g = (img->pixels[i][j].g + brightness > 255) ? 255 : img->pixels[i][j].g + brightness;
            img->pixels[i][j].b = (img->pixels[i][j].b + brightness > 255) ? 255 : img->pixels[i][j].b + brightness;
        }
    }
}

void adjustContrast(Image *img, float contrast) {
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            img->pixels[i][j].r = (uint8_t) ((img->pixels[i][j].r - 128) * contrast + 128);
            img->pixels[i][j].g = (uint8_t) ((img->pixels[i][j].g - 128) * contrast + 128);
            img->pixels[i][j].b = (uint8_t) ((img->pixels[i][j].b - 128) * contrast + 128);
        }
    }
}

void printImage(const Image *img) {
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            printf("(%3d, %3d, %3d) ", img->pixels[i][j].r, img->pixels[i][j].g, img->pixels[i][j].b);
        }
        printf("\n");
    }
}