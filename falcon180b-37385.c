//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define PIXEL_SIZE 4
#define NUM_COLORS 256

typedef struct {
    int r;
    int g;
    int b;
} Color;

Color palette[NUM_COLORS];
int image[HEIGHT][WIDTH];

void init_palette() {
    for (int i = 0; i < NUM_COLORS; i++) {
        palette[i].r = i;
        palette[i].g = i;
        palette[i].b = i;
    }
}

void generate_image() {
    srand(time(NULL));

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int color_index = rand() % NUM_COLORS;
            int r = palette[color_index].r;
            int g = palette[color_index].g;
            int b = palette[color_index].b;

            image[y][x] = (r << 16) | (g << 8) | b;
        }
    }
}

void save_image(const char* filename) {
    FILE* fp = fopen(filename, "wb");

    if (fp == NULL) {
        printf("Error: could not open file '%s'\n", filename);
        exit(1);
    }

    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int color_index = image[y][x] >> 16;
            int r = (palette[color_index].r >> 5) * 31;
            int g = (palette[color_index].g >> 5) * 63;
            int b = (palette[color_index].b >> 5) * 31;
            fprintf(fp, "%c%c%c", r, g, b);
        }
    }

    fclose(fp);
}

int main() {
    init_palette();
    generate_image();
    save_image("pixel_art.png");

    return 0;
}