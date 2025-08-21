//MISTRAL-7B DATASET v1.0 Category: Pixel Art Generator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 32
#define HEIGHT 32
#define BITS_PER_PIXEL 8
#define PALETTE_SIZE 16

typedef struct {
    unsigned char r, g, b;
} Color;

Color palette[PALETTE_SIZE];
unsigned char image[WIDTH][HEIGHT];

void init_palette() {
    int i;
    for (i = 0; i < PALETTE_SIZE; i++) {
        palette[i].r = (i / 8) * 32;
        palette[i].g = (i % 8 * 32) + (i / 8) % 32;
        palette[i].b = (i % 8 * 32) * 2 + (i % 8) % 32;
    }
}

void randomize_image() {
    int x, y, i;
    srand(time(NULL));
    for (x = 0; x < WIDTH; x++) {
        for (y = 0; y < HEIGHT; y++) {
            image[x][y] = rand() % PALETTE_SIZE;
        }
    }
}

void save_image(const char *filename) {
    FILE *fp;
    int x, y, index;
    unsigned char header[2], data[WIDTH][HEIGHT];
    size_t len;

    fp = fopen(filename, "wb");
    if (fp == NULL) {
        fprintf(stderr, "Could not open file '%s'\n", filename);
        exit(EXIT_FAILURE);
    }

    header[0] = 0x00;
    header[1] = (WIDTH >> 1) | (HEIGHT << 3);

    fwrite(header, sizeof(header), 1, fp);

    for (x = 0; x < WIDTH; x++) {
        for (y = 0; y < HEIGHT; y++) {
            index = image[x][y];
            data[x][y] = palette[index].r;
        }
    }

    len = WIDTH * HEIGHT;
    fwrite(data, sizeof(data[0]), len, fp);

    fclose(fp);
}

int main() {
    init_palette();
    randomize_image();
    save_image("output.png");
    return 0;
}