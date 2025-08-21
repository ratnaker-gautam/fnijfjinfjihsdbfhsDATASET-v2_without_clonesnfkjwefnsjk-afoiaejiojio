//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 60

typedef struct {
    unsigned char r, g, b;
} pixel;

pixel image[WIDTH * HEIGHT];

void load_image(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        perror("fopen");
        exit(1);
    }

    fread(image, sizeof(pixel), WIDTH * HEIGHT, fp);
    fclose(fp);
}

void convert_to_ascii() {
    char ascii_image[WIDTH * HEIGHT];

    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        double luma = 0.2126 * image[i].r + 0.7152 * image[i].g + 0.0722 * image[i].b;
        int ascii_value = (int)round(luma / 255.0 * 255.0);

        ascii_image[i] = " .,-~:;=!*#$@"[(int)(ascii_value / 25.0)];
    }

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", ascii_image[i * WIDTH + j]);
        }
        printf("\n");
    }
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <image file>\n", argv[0]);
        return 1;
    }

    load_image(argv[1]);
    convert_to_ascii();

    return 0;
}