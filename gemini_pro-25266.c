//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 24

unsigned char image[WIDTH * HEIGHT];

void read_image(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        perror("fopen");
        exit(EXIT_FAILURE);
    }
    fread(image, sizeof(image), 1, fp);
    fclose(fp);
}

void write_ascii_art(const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (!fp) {
        perror("fopen");
        exit(EXIT_FAILURE);
    }
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int intensity = image[y * WIDTH + x];
            char c;
            if (intensity < 32) {
                c = ' ';
            } else if (intensity < 64) {
                c = '.';
            } else if (intensity < 96) {
                c = ',';
            } else if (intensity < 128) {
                c = ':';
            } else if (intensity < 160) {
                c = ';';
            } else if (intensity < 192) {
                c = '=';
            } else if (intensity < 224) {
                c = '+';
            } else {
                c = '#';
            }
            fprintf(fp, "%c", c);
        }
        fprintf(fp, "\n");
    }
    fclose(fp);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input image> <output ASCII art>\n", argv[0]);
        exit(EXIT_FAILURE);
    }
    read_image(argv[1]);
    write_ascii_art(argv[2]);
    return EXIT_SUCCESS;
}