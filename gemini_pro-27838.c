//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 500
#define HEIGHT 500

typedef struct {
    unsigned char r, g, b;
} pixel;

pixel image[WIDTH][HEIGHT];

void load_image(char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        perror("Error opening file");
        exit(1);
    }

    fread(image, sizeof(pixel), WIDTH * HEIGHT, fp);
    fclose(fp);
}

void convert_to_ascii() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            double brightness = (0.2126 * image[i][j].r) + (0.7152 * image[i][j].g) + (0.0722 * image[i][j].b);
            char c;
            if (brightness < 30) {
                c = '#';
            } else if (brightness < 60) {
                c = '@';
            } else if (brightness < 90) {
                c = ':';
            } else if (brightness < 120) {
                c = '.';
            } else if (brightness < 150) {
                c = ' ';
            } else {
                c = ' ';
            }
            printf("%c", c);
        }
        printf("\n");
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <image file>\n", argv[0]);
        exit(1);
    }

    load_image(argv[1]);
    convert_to_ascii();

    return 0;
}