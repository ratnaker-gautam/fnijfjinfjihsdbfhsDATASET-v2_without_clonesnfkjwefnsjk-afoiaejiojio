//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 100
#define HEIGHT 100

typedef struct {
    unsigned char r, g, b;
} Color;

typedef struct {
    Color pixels[WIDTH][HEIGHT];
} Image;

void read_image(Image *image, char *filename) {
    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        fprintf(stderr, "Error: could not open file %s\n", filename);
        exit(1);
    }

    fread(image->pixels, sizeof(Color), WIDTH * HEIGHT, file);
    fclose(file);
}

void write_ascii_art(Image *image, char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        fprintf(stderr, "Error: could not open file %s\n", filename);
        exit(1);
    }

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            Color color = image->pixels[i][j];
            double brightness = (color.r + color.g + color.b) / 3.0;
            char character = '@';

            if (brightness > 255 * 0.9) {
                character = ' ';
            } else if (brightness > 255 * 0.8) {
                character = '.';
            } else if (brightness > 255 * 0.7) {
                character = ',';
            } else if (brightness > 255 * 0.6) {
                character = ':';
            } else if (brightness > 255 * 0.5) {
                character = '-';
            } else if (brightness > 255 * 0.4) {
                character = '=';
            } else if (brightness > 255 * 0.3) {
                character = '+';
            } else if (brightness > 255 * 0.2) {
                character = '*';
            } else if (brightness > 255 * 0.1) {
                character = '#';
            } else {
                character = '%';
            }

            fprintf(file, "%c", character);
        }

        fprintf(file, "\n");
    }

    fclose(file);
}

int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input image> <output text file>\n", argv[0]);
        exit(1);
    }

    Image image;
    read_image(&image, argv[1]);
    write_ascii_art(&image, argv[2]);

    return 0;
}