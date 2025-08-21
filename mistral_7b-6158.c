//MISTRAL-7B DATASET v1.0 Category: Image to ASCII art converter ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define WIDTH 30
#define HEIGHT 10

typedef struct {
    unsigned char r, g, b;
} pixel_t;

void read_image(const char *filename, pixel_t image[HEIGHT][WIDTH]) {
    FILE *fp;
    int x, y;
    pixel_t temp_pixel;

    fp = fopen(filename, "rb");

    if (fp == NULL) {
        fprintf(stderr, "Could not open file %s.\n", filename);
        exit(EXIT_FAILURE);
    }

    fread(&(image[0][0]), sizeof(pixel_t), HEIGHT * WIDTH, fp);

    fclose(fp);
}

void print_pixel(FILE *out, pixel_t pixel) {
    int intensity;

    intensity = (pixel.r + pixel.g + pixel.b) / 3;

    switch (intensity) {
        case 0:
            fprintf(out, "  ");
            break;
        case 1:
        case 2:
        case 3:
            fprintf(out, " . ");
            break;
        case 4:
        case 5:
        case 6:
            fprintf(out, " : ");
            break;
        case 7:
        case 8:
        case 9:
            fprintf(out, " # ");
            break;
        default:
            fprintf(out, " X ");
            break;
    }
}

void print_image(const pixel_t image[HEIGHT][WIDTH]) {
    int x, y, width_remainder;
    FILE *out;

    out = stdout;

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            print_pixel(out, image[y][x]);
        }
        width_remainder = WIDTH % 10;
        if (width_remainder > 0) {
            for (int i = 0; i < 10 - width_remainder; i++) {
                fprintf(out, " ");
            }
            fprintf(out, "\n");
        }
    }
}

int main(int argc, char *argv[]) {
    pixel_t image[HEIGHT][WIDTH];

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <image_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    read_image(argv[1], image);
    print_image(image);

    return EXIT_SUCCESS;
}