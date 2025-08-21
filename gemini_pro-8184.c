//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 60

typedef struct {
    unsigned char r, g, b;
} pixel;

pixel image[WIDTH][HEIGHT];

void load_image(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        perror("fopen");
        exit(EXIT_FAILURE);
    }

    fread(image, sizeof(pixel), WIDTH * HEIGHT, fp);
    fclose(fp);
}

void convert_to_ascii() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double brightness = (0.2126 * image[x][y].r) + (0.7152 * image[x][y].g) + (0.0722 * image[x][y].b);
            char c;
            if (brightness < 30) {
                c = '#';
            } else if (brightness < 60) {
                c = '%';
            } else if (brightness < 90) {
                c = ';';
            } else if (brightness < 120) {
                c = ':';
            } else if (brightness < 150) {
                c = ',';
            } else if (brightness < 180) {
                c = ' ';
            } else if (brightness < 210) {
                c = '.';
            } else {
                c = ' ';
            }
            printf("%c", c);
        }
        printf("\n");
    }
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <image.bmp>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    load_image(argv[1]);
    convert_to_ascii();

    return 0;
}