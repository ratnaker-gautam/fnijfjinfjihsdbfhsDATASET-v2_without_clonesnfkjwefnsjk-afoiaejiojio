//GPT-4o-mini DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define WIDTH 800
#define HEIGHT 600

typedef struct {
    uint8_t r, g, b;
} Pixel;

typedef struct {
    Pixel pixels[HEIGHT][WIDTH];
} Image;

void load_image(const char *filename, Image *img) {
    FILE *f = fopen(filename, "rb");
    if (!f) {
        fprintf(stderr, "Could not open file %s\n", filename);
        exit(1);
    }
    fread(img->pixels, sizeof(Pixel), WIDTH * HEIGHT, f);
    fclose(f);
}

void save_image(const char *filename, Image *img) {
    FILE *f = fopen(filename, "wb");
    if (!f) {
        fprintf(stderr, "Could not save file %s\n", filename);
        exit(1);
    }
    fwrite(img->pixels, sizeof(Pixel), WIDTH * HEIGHT, f);
    fclose(f);
}

void flip_image(Image *img) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH / 2; x++) {
            Pixel temp = img->pixels[y][x];
            img->pixels[y][x] = img->pixels[y][WIDTH - x - 1];
            img->pixels[y][WIDTH - x - 1] = temp;
        }
    }
}

void adjust_brightness(Image *img, int increment) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            img->pixels[y][x].r = (img->pixels[y][x].r + increment) > 255 ? 255 : (img->pixels[y][x].r + increment);
            img->pixels[y][x].g = (img->pixels[y][x].g + increment) > 255 ? 255 : (img->pixels[y][x].g + increment);
            img->pixels[y][x].b = (img->pixels[y][x].b + increment) > 255 ? 255 : (img->pixels[y][x].b + increment);
        }
    }
}

void adjust_contrast(Image *img, float factor) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            img->pixels[y][x].r = (uint8_t)(factor * (img->pixels[y][x].r - 128) + 128);
            img->pixels[y][x].g = (uint8_t)(factor * (img->pixels[y][x].g - 128) + 128);
            img->pixels[y][x].b = (uint8_t)(factor * (img->pixels[y][x].b - 128) + 128);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 5) {
        fprintf(stderr, "Usage: %s <input> <output> <flip(0/1)> <brightness_offset> <contrast_factor>\n", argv[0]);
        return 1;
    }

    Image img;
    load_image(argv[1], &img);

    if (atoi(argv[3]) == 1) {
        flip_image(&img);
    }

    int brightness = atoi(argv[4]);
    adjust_brightness(&img, brightness);

    float contrast = atof(argv[5]);
    adjust_contrast(&img, contrast);

    save_image(argv[2], &img);
    printf("Processing complete. Image saved as %s\n", argv[2]);

    return 0; 
}