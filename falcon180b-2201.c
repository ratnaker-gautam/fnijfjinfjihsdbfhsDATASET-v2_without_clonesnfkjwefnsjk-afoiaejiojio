//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

#define WIDTH 256
#define HEIGHT 256
#define MAX_VALUE 255

typedef struct {
    int x, y;
} Point;

typedef enum {
    RED,
    GREEN,
    BLUE
} Color;

typedef struct {
    int r, g, b;
} Pixel;

typedef struct {
    Pixel *pixels;
    int width;
    int height;
} Image;

void createImage(Image *image) {
    image->pixels = malloc(WIDTH * HEIGHT * sizeof(Pixel));
    if (image->pixels == NULL) {
        printf("Failed to allocate memory for image\n");
        exit(1);
    }
    image->width = WIDTH;
    image->height = HEIGHT;
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        image->pixels[i].r = rand() % MAX_VALUE;
        image->pixels[i].g = rand() % MAX_VALUE;
        image->pixels[i].b = rand() % MAX_VALUE;
    }
}

void displayImage(Image *image) {
    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width; x++) {
            Pixel pixel = image->pixels[y * image->width + x];
            printf("(%d,%d,%d) ", pixel.r, pixel.g, pixel.b);
        }
        printf("\n");
    }
}

void addWatermark(Image *image, char *watermark) {
    int watermarkWidth = strlen(watermark);
    int watermarkHeight = strlen(watermark) * 8;
    Image watermarkImage;
    createImage(&watermarkImage);
    for (int i = 0; i < watermarkWidth; i++) {
        for (int j = 0; j < watermarkHeight; j++) {
            int index = i * watermarkHeight + j;
            if (watermark[i] == '1') {
                watermarkImage.pixels[index].r = MAX_VALUE;
            } else {
                watermarkImage.pixels[index].r = 0;
            }
        }
    }
    for (int y = 0; y < watermarkHeight; y++) {
        for (int x = 0; x < watermarkWidth; x++) {
            Pixel pixel = watermarkImage.pixels[y * watermarkWidth + x];
            Pixel *targetPixel = &image->pixels[(y * image->width + x) * 3];
            targetPixel->r = (targetPixel->r + pixel.r) / 2;
            targetPixel->g = (targetPixel->g + pixel.g) / 2;
            targetPixel->b = (targetPixel->b + pixel.b) / 2;
        }
    }
}

int main() {
    Image image;
    createImage(&image);
    char *watermark = "Digital Watermarking Example";
    addWatermark(&image, watermark);
    displayImage(&image);
    return 0;
}