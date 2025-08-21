//MISTRAL-7B DATASET v1.0 Category: Image to ASCII art converter ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 30
#define HEIGHT 10
#define MAX_CHAR 94 // number of printable ASCII characters
#define SCALE 10 // to adjust the precision of conversion

typedef struct {
    unsigned char r, g, b;
} pixel;

pixel image[HEIGHT][WIDTH];
char ascii[HEIGHT][WIDTH * 3];

void rgb_to_ascii(pixel p) {
    int intensity = (p.r + p.g + p.b) / 3;
    char c = ' ';

    if (intensity <= 0) {
        c = ' ';
    } else if (intensity <= 32) {
        c = '.' ;
    } else if (intensity <= 64) {
        c = ':' ;
    } else if (intensity <= 96) {
        c = '!' ;
    } else {
        int index = intensity % MAX_CHAR;
        c = index + 96;
    }

    printf("%c", c);
}

void convert_image_to_ascii(void) {
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            pixel p = image[i][j];
            int index = j * 3 + i * (WIDTH * 3);

            rgb_to_ascii(p);
            ascii[i][index + 1] = ' ';
            ascii[i][index + 2] = ' ';
        }
        printf("\n");
    }
}

void load_image(const char *filename) {
    FILE *fp = fopen(filename, "rb");

    if (fp == NULL) {
        printf("Could not open file %s.\n", filename);
        exit(EXIT_FAILURE);
    }

    fread(image, sizeof(pixel), WIDTH * HEIGHT, fp);
    fclose(fp);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Usage: %s <image_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    load_image(argv[1]);
    convert_image_to_ascii();

    return EXIT_SUCCESS;
}