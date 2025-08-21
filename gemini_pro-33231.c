//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600

typedef struct {
    double x;
    double y;
} point_t;

typedef struct {
    point_t min;
    point_t max;
} rectangle_t;

typedef struct {
    int max_iterations;
    rectangle_t bounds;
} fractal_params_t;

int mandelbrot(point_t c, fractal_params_t params) {
    int iterations = 0;
    point_t z = {0, 0};

    while (iterations < params.max_iterations && z.x * z.x + z.y * z.y < 4) {
        double temp = z.x * z.x - z.y * z.y + c.x;
        z.y = 2 * z.x * z.y + c.y;
        z.x = temp;
        iterations++;
    }

    return iterations;
}

void render_fractal(fractal_params_t params) {
    FILE *fp = fopen("fractal.ppm", "w");
    fprintf(fp, "P3\n%d %d\n255\n", WIDTH, HEIGHT);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            point_t c = {
                params.bounds.min.x + (params.bounds.max.x - params.bounds.min.x) * x / WIDTH,
                params.bounds.min.y + (params.bounds.max.y - params.bounds.min.y) * y / HEIGHT
            };

            int iterations = mandelbrot(c, params);

            if (iterations == params.max_iterations) {
                fprintf(fp, "0 0 0 ");
            } else {
                int color = 255 * iterations / params.max_iterations;
                fprintf(fp, "%d %d %d ", color, color, color);
            }
        }

        fprintf(fp, "\n");
    }

    fclose(fp);
}

int main() {
    fractal_params_t params = {
        .max_iterations = 256,
        .bounds = {
            .min = {-2.0, -1.2},
            .max = {1.0, 1.2}
        }
    };

    render_fractal(params);

    return 0;
}