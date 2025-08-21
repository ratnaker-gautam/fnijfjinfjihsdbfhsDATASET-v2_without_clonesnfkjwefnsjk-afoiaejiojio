//MISTRAL-7B DATASET v1.0 Category: Pixel Art Generator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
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
        palette[i] = (Color){i * 32, i * 32, i * 32};
    }
}

void generate_image() {
    int x, y, index;
    srand(time(NULL));
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            index = rand() % PALETTE_SIZE;
            image[x][y] = index;
        }
    }
}

void save_image(const char *filename) {
    FILE *fp;
    int x, y;
    fp = fopen(filename, "wb");

    fprintf(fp, "P5\n%d %d\n%d\n", WIDTH, HEIGHT, PALETTE_SIZE);

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            fprintf(fp, "%d ", image[x][y]);
        }
        fprintf(fp, "\n");
    }

    fclose(fp);
}

int main() {
    init_palette();
    generate_image();
    save_image("output.pgm");
    return 0;
}