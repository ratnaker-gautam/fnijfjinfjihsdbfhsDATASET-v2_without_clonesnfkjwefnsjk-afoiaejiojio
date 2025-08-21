//Falcon-180B DATASET v1.0 Category: Image to ASCII art converter ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 24

typedef struct {
    int x, y;
    char c;
    int r, g, b;
} pixel;

pixel *image_to_ascii(FILE *fp) {
    fseek(fp, 0, SEEK_SET);
    fseek(fp, 18, SEEK_SET);
    int width, height;
    fread(&width, 4, 1, fp);
    fread(&height, 4, 1, fp);
    fseek(fp, 54, SEEK_SET);
    pixel *pixels = malloc(sizeof(pixel) * width * height);
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            fread(&pixels[y * width + x].r, 1, 1, fp);
            fread(&pixels[y * width + x].g, 1, 1, fp);
            fread(&pixels[y * width + x].b, 1, 1, fp);
        }
    }
    return pixels;
}

void print_ascii(pixel *pixels) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            pixel p = pixels[(y * WIDTH + x) % (WIDTH * HEIGHT)];
            if (p.r < 128) {
                printf(" ");
            } else if (p.r < 192) {
                printf(".");
            } else if (p.r < 224) {
                printf("-");
            } else {
                printf("=");
            }
        }
        printf("\n");
    }
}

int main(int argc, char **argv) {
    if (argc!= 2) {
        printf("Usage: %s <image.bmp>\n", argv[0]);
        return 1;
    }
    FILE *fp = fopen(argv[1], "rb");
    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }
    pixel *pixels = image_to_ascii(fp);
    fclose(fp);
    print_ascii(pixels);
    free(pixels);
    return 0;
}