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
    int x, y;
} Vector2;

typedef struct {
    int r, g, b;
} Color;

Color color_map[COLOR_MAP_SIZE];

void init_color_map() {
    for (int i = 0; i < COLOR_MAP_SIZE; ++i) {
        float hue = (float)i / COLOR_MAP_SIZE;
        color_map[i].r = (int)(255 * hue);
        color_map[i].g = (int)(255 * hue);
        color_map[i].b = (int)(255 * hue);
    }
}

int mandelbrot(Vector2 c, int max_iterations) {
    Vector2 z = {0, 0};
    for (int i = 0; i < max_iterations; ++i) {
        z.x = z.x * z.x - z.y * z.y + c.x;
        z.y = 2 * z.x * z.y + c.y;
        if (z.x * z.x + z.y * z.y > 4) {
            return i;
        }
    }
    return max_iterations;
}

void render_fractal(FILE *fp) {
    srand(time(NULL));
    init_color_map();

    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            Vector2 c = {x / WIDTH * 3 - 2, y / HEIGHT * 2 - 1};
            int iterations = mandelbrot(c, MAX_ITERATIONS);
            Color color = color_map[iterations % COLOR_MAP_SIZE];

            fprintf(fp, "%c%c%c", color.r, color.g, color.b);
        }
    }
}

int main() {
    FILE *fp = fopen("fractal.ppm", "wb");
    if (!fp) {
        fprintf(stderr, "Error: could not open file.\n");
        return 1;
    }

    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    render_fractal(fp);

    fclose(fp);
    return 0;
}