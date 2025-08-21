//GPT-4o-mini DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 1024
#define MAX_HEIGHT 768
#define MAX_COLOR_VALUE 255

typedef unsigned char uchar;

typedef struct {
    uchar r, g, b;
} Pixel;

typedef struct {
    char fileType[3];
    int width, height, maxColorValue;
    Pixel pixels[MAX_HEIGHT][MAX_WIDTH];
} Image;

void readImage(const char* filename, Image* img);
void writeImage(const char* filename, const Image* img);
void flipImage(Image* img);
void changeBrightness(Image* img, int value);
void changeContrast(Image* img, float contrastFactor);

int main(int argc, char *argv[]) {
    if (argc < 4) {
        fprintf(stderr, "Usage: %s <input_image> <output_image> <brightness_change> [<contrast_factor> | <flip>]\n", argv[0]);
        return 1;
    }

    Image img;
    readImage(argv[1], &img);

    int brightnessChange = atoi(argv[3]);
    changeBrightness(&img, brightnessChange);

    if (argc == 5) {
        if (strcmp(argv[4], "flip") == 0) {
            flipImage(&img);
        } else {
            float contrastFactor = atof(argv[4]);
            changeContrast(&img, contrastFactor);
        }
    }

    writeImage(argv[2], &img);

    return 0;
}

void readImage(const char* filename, Image* img) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Failed to open input file");
        exit(1);
    }

    fscanf(file, "%2s", img->fileType);
    fscanf(file, "%d %d", &img->width, &img->height);
    fscanf(file, "%d", &img->maxColorValue);
    fread(img->pixels, sizeof(Pixel), img->width * img->height, file);
    fclose(file);
}

void writeImage(const char* filename, const Image* img) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        perror("Failed to open output file");
        exit(1);
    }

    fprintf(file, "%s\n", img->fileType);
    fprintf(file, "%d %d\n", img->width, img->height);
    fprintf(file, "%d\n", img->maxColorValue);
    fwrite(img->pixels, sizeof(Pixel), img->width * img->height, file);
    fclose(file);
}

void flipImage(Image* img) {
    Pixel temp;
    for (int y = 0; y < img->height; y++) {
        for (int x = 0; x < img->width / 2; x++) {
            temp = img->pixels[y][x];
            img->pixels[y][x] = img->pixels[y][img->width - 1 - x];
            img->pixels[y][img->width - 1 - x] = temp;
        }
    }
}

void changeBrightness(Image* img, int value) {
    for (int y = 0; y < img->height; y++) {
        for (int x = 0; x < img->width; x++) {
            img->pixels[y][x].r = (img->pixels[y][x].r + value > MAX_COLOR_VALUE) ? MAX_COLOR_VALUE : 
                                   (img->pixels[y][x].r + value < 0) ? 0 : img->pixels[y][x].r + value;

            img->pixels[y][x].g = (img->pixels[y][x].g + value > MAX_COLOR_VALUE) ? MAX_COLOR_VALUE :
                                   (img->pixels[y][x].g + value < 0) ? 0 : img->pixels[y][x].g + value;

            img->pixels[y][x].b = (img->pixels[y][x].b + value > MAX_COLOR_VALUE) ? MAX_COLOR_VALUE :
                                   (img->pixels[y][x].b + value < 0) ? 0 : img->pixels[y][x].b + value;
        }
    }
}

void changeContrast(Image* img, float contrastFactor) {
    for (int y = 0; y < img->height; y++) {
        for (int x = 0; x < img->width; x++) {
            img->pixels[y][x].r = (uchar) (MAX_COLOR_VALUE * ((img->pixels[y][x].r / (float)MAX_COLOR_VALUE - 0.5) * contrastFactor + 0.5));
            img->pixels[y][x].g = (uchar) (MAX_COLOR_VALUE * ((img->pixels[y][x].g / (float)MAX_COLOR_VALUE - 0.5) * contrastFactor + 0.5));
            img->pixels[y][x].b = (uchar) (MAX_COLOR_VALUE * ((img->pixels[y][x].b / (float)MAX_COLOR_VALUE - 0.5) * contrastFactor + 0.5));

            if (img->pixels[y][x].r > MAX_COLOR_VALUE) img->pixels[y][x].r = MAX_COLOR_VALUE;
            if (img->pixels[y][x].g > MAX_COLOR_VALUE) img->pixels[y][x].g = MAX_COLOR_VALUE;
            if (img->pixels[y][x].b > MAX_COLOR_VALUE) img->pixels[y][x].b = MAX_COLOR_VALUE;
        }
    }
}