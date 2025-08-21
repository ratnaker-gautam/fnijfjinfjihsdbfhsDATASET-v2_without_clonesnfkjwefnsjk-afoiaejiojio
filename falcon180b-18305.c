//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000
#define COLOR_MAP_SIZE 256

typedef struct {
    double x, y;
} Vector;

typedef struct {
    int r, g, b;
} Color;

Color color_map[COLOR_MAP_SIZE];

void init_color_map() {
    for (int i = 0; i < COLOR_MAP_SIZE; i++) {
        double hue = (double)i / COLOR_MAP_SIZE;
        color_map[i].r = (int)(255 * hue);
        color_map[i].g = (int)(255 * hue);
        color_map[i].b = (int)(255 * hue);
    }
}

int mandelbrot(double x, double y) {
    Vector z = {0, 0};
    int iterations = 0;

    while (iterations < MAX_ITERATIONS && z.x * z.x + z.y * z.y < 4) {
        double new_x = z.x * z.x - z.y * z.y + x;
        double new_y = 2 * z.x * z.y + y;
        z.x = new_x;
        z.y = new_y;
        iterations++;
    }

    return iterations;
}

void render_fractal(FILE *fp) {
    double x_min = -2.0;
    double x_max = 1.0;
    double y_min = -1.5;
    double y_max = 1.5;

    for (int y = 0; y < HEIGHT; y++) {
        double y_pos = y_min + (y_max - y_min) * (double)y / (HEIGHT - 1);

        for (int x = 0; x < WIDTH; x++) {
            double x_pos = x_min + (x_max - x_min) * (double)x / (WIDTH - 1);

            int iterations = mandelbrot(x_pos, y_pos);
            Color color = color_map[(iterations * COLOR_MAP_SIZE) / MAX_ITERATIONS];

            fprintf(fp, "%c%c%c", (int)(color.r / 255.0 * 100), (int)(color.g / 255.0 * 100), (int)(color.b / 255.0 * 100));
        }
    }
}

int main() {
    srand(time(NULL));

    init_color_map();

    FILE *fp = fopen("fractal.ppm", "wb");

    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    fprintf(fp, "P6\n%d %d\n%d\n", WIDTH, HEIGHT, 255);

    render_fractal(fp);

    fclose(fp);

    return 0;
}