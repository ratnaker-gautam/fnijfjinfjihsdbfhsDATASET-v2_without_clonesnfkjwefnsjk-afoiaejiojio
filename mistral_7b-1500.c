//MISTRAL-7B DATASET v1.0 Category: Pixel Art Generator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>

typedef struct {
    uint8_t r;
    uint8_t g;
    uint8_t b;
} pixel;

#define WIDTH 25
#define HEIGHT 25
#define KEY 0xDEADBEEF

void generate_pixel_art(pixel art[][WIDTH]) {
    srand(time(NULL));

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            art[i][j].r = rand() ^ KEY;
            art[i][j].g = rand() ^ KEY;
            art[i][j].b = rand() ^ KEY;
        }
    }
}

void save_pixel_art(const char *filename, const pixel art[][WIDTH]) {
    FILE *fp;

    fp = fopen(filename, "wb");
    if (fp == NULL) {
        fprintf(stderr, "Could not open output file.\n");
        exit(EXIT_FAILURE);
    }

    fwrite("PM\n", 2, 1, fp);
    fwrite("5\n", 1, 1, fp);
    fwrite("25\n", 1, 1, fp);
    fwrite("25\n", 1, 1, fp);
    fwrite("255\n", 1, 1, fp);

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            fwrite(&art[i][j].b, 1, 1, fp);
            fwrite(&art[i][j].g, 1, 1, fp);
            fwrite(&art[i][j].r, 1, 1, fp);
        }
    }

    fclose(fp);
}

int main() {
    pixel art[HEIGHT][WIDTH];

    generate_pixel_art(art);
    save_pixel_art("output.ppm", art);

    return EXIT_SUCCESS;
}