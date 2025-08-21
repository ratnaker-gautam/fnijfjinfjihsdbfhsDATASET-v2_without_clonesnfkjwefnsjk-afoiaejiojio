//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000
#define COLOR_MAP_SIZE 256
#define COLOR_MAP_FILE "color_map.txt"

typedef struct {
    int x, y;
} Point;

typedef struct {
    int r, g, b;
} Color;

void draw_pixel(int x, int y, Color color) {
    printf("#%02X%02X%02X\n", color.r, color.g, color.b);
}

Color get_color(int iterations) {
    int index = iterations % COLOR_MAP_SIZE;
    FILE *color_map_file = fopen(COLOR_MAP_FILE, "r");
    Color color = {0, 0, 0};
    if (color_map_file!= NULL) {
        fseek(color_map_file, index * sizeof(Color), SEEK_SET);
        fread(&color, sizeof(Color), 1, color_map_file);
        fclose(color_map_file);
    }
    return color;
}

void generate_fractal(int x1, int y1, int x2, int y2, int iterations) {
    if (iterations == MAX_ITERATIONS) {
        draw_pixel(x1, y1, get_color(iterations));
        return;
    }

    double real = x1;
    double imag = y1;
    int count = 0;

    while (count < iterations) {
        double new_real = real * real - imag * imag + x2;
        double new_imag = 2 * real * imag + y2;

        if (new_real * new_real + new_imag * new_imag > 4) {
            break;
        }

        real = new_real;
        imag = new_imag;
        count++;
    }

    generate_fractal(x1, y1, real, imag, iterations + 1);
    generate_fractal(real, imag, x2, y2, iterations + 1);
}

int main() {
    FILE *color_map_file = fopen(COLOR_MAP_FILE, "w");

    for (int i = 0; i < COLOR_MAP_SIZE; i++) {
        Color color = {i * 8, i * 8, i * 8};
        fwrite(&color, sizeof(Color), 1, color_map_file);
    }

    fclose(color_map_file);

    generate_fractal(0, HEIGHT / 2, WIDTH / 2, 0, 0);

    return 0;
}