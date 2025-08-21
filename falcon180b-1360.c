//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define WIDTH 512
#define HEIGHT 512

#define PI 3.14159265358979323846

typedef struct {
    int x, y;
} Point;

typedef struct {
    int r, g, b;
} Color;

void generateImage(Color *image);
void addWatermark(Color *image, char *watermark);
void saveImage(Color *image, char *filename);

int main() {
    srand(time(NULL));

    Color image[WIDTH * HEIGHT];
    generateImage(image);

    char watermark[10];
    sprintf(watermark, "%d", rand() % 1000);

    addWatermark(image, watermark);

    saveImage(image, "watermarked.bmp");

    return 0;
}

void generateImage(Color *image) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            image[y * WIDTH + x].r = rand() % 256;
            image[y * WIDTH + x].g = rand() % 256;
            image[y * WIDTH + x].b = rand() % 256;
        }
    }
}

void addWatermark(Color *image, char *watermark) {
    int watermarkSize = strlen(watermark);
    int watermarkWidth = (watermarkSize * 8) + 2;
    int watermarkHeight = 16;
    int watermarkX = WIDTH - watermarkWidth - 1;
    int watermarkY = HEIGHT - watermarkHeight - 1;

    for (int y = 0; y < watermarkHeight; y++) {
        for (int x = 0; x < watermarkWidth; x++) {
            int index = (watermarkY + y) * WIDTH + (watermarkX + x);
            int color = (int)pow(2, (double)watermark[y * watermarkWidth + x] - 48);

            if (color == 0) {
                image[index].r -= 10;
                image[index].g -= 10;
                image[index].b -= 10;
            } else {
                image[index].r += 10;
                image[index].g += 10;
                image[index].b += 10;
            }
        }
    }
}

void saveImage(Color *image, char *filename) {
    FILE *file = fopen(filename, "wb");

    if (file == NULL) {
        printf("Error: could not save image.\n");
        exit(1);
    }

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            Color pixel = image[y * WIDTH + x];
            fputc(pixel.r, file);
            fputc(pixel.g, file);
            fputc(pixel.b, file);
        }
    }

    fclose(file);
}