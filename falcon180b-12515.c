//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 1000
#define COLOR_COUNT 256

int screen[HEIGHT][WIDTH];
int color_map[COLOR_COUNT][3] = {
    {0, 0, 0}, {0, 0, 1}, {0, 1, 0}, {0, 1, 1}, {1, 0, 0}, {1, 0, 1}, {1, 1, 0}, {1, 1, 1}
};

void init_fractal() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            screen[y][x] = 0;
        }
    }
}

void draw_fractal(int x, int y, int iter) {
    if (iter == MAX_ITER) {
        screen[y][x] = 1;
    } else if (iter % 2 == 0) {
        int c = rand() % COLOR_COUNT;
        screen[y][x] = color_map[c][0] + screen[y][x];
    } else {
        int c = rand() % COLOR_COUNT;
        screen[y][x] = color_map[c][1] + screen[y][x];
    }
}

void generate_fractal() {
    srand(time(NULL));
    init_fractal();
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int iter = rand() % MAX_ITER;
            draw_fractal(x, y, iter);
        }
    }
}

void save_fractal(const char* filename) {
    FILE* fp = fopen(filename, "wb");
    if (fp == NULL) {
        printf("Error: Could not open file '%s'\n", filename);
        return;
    }
    for (int y = 0; y < HEIGHT; y++) {
        fwrite(screen[y], sizeof(int), WIDTH, fp);
    }
    fclose(fp);
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s [filename]\n", argv[0]);
        return 1;
    }
    char* filename = argv[1];
    generate_fractal();
    save_fractal(filename);
    return 0;
}