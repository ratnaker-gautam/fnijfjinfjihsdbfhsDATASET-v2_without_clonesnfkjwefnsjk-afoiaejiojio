//MISTRAL-7B DATASET v1.0 Category: Image to ASCII art converter ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <complex.h>
#include <ctype.h>

#define WIDTH 51
#define HEIGHT 21

typedef struct {
    unsigned char r, g, b;
} pixel_t;

void image_to_ascii(const unsigned char *image, FILE *fp) {
    const int ascii_chars = '~' - ' ';
    const float max_intensity = 255.0f;
    const float char_height = 1.5f;
    const float char_width = (float)ascii_chars / WIDTH;
    const float char_offset = (float)ascii_chars / 2.0f;
    const float line_height = char_height;
    const float image_scale = (float)HEIGHT / max_intensity;

    int x, y;
    float intensity;
    char ascii_char;

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            intensity = (image[y * WIDTH + x] / 255.0f) * image_scale;
            ascii_char = ' ';

            if (intensity > 0.0f) {
                ascii_char = ' ' + (int)floor((intensity - floorf(intensity)) * char_width + 0.5f) % ascii_chars;
            }

            fprintf(fp, "%c", ascii_char);
        }

        fputc('\n', fp);
    }
}

void load_image(const char *filename, unsigned char *image) {
    FILE *fp;
    int x, y, components;

    fp = fopen(filename, "rb");

    if (fp == NULL) {
        fprintf(stderr, "Error: Could not open file '%s'\n", filename);
        exit(1);
    }

    fread(&components, sizeof(int), 1, fp);

    if (components != 3) {
        fprintf(stderr, "Error: Image must be RGB (3 components)\n");
        exit(1);
    }

    fread(image, sizeof(pixel_t), WIDTH * HEIGHT, fp);

    fclose(fp);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <image.bmp>\n", argv[0]);
        return 1;
    }

    unsigned char image[WIDTH * HEIGHT];

    load_image(argv[1], image);

    FILE *fp = fopen("output.asc", "w");

    if (fp == NULL) {
        fprintf(stderr, "Error: Could not open output file 'output.asc'\n");
        return 1;
    }

    image_to_ascii(image, fp);

    fclose(fp);

    return 0;
}