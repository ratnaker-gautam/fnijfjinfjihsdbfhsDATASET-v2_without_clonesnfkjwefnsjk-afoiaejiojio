//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 255

static double hue2rgb(double p, double q, double t) {
    if (t < 0) t += 1;
    if (t > 1) t -= 1;
    if (t < 1/6) return p + (q - p) * 6 * t;
    if (t < 1/2) return q;
    if (t < 2/3) return p + (q - p) * (2/3 - t) * 6;
    return p;
}

static int palette(int iter) {
    if (iter == MAX_ITERATIONS) return 0x000000;
    double t = iter / (double)MAX_ITERATIONS;
    double r = hue2rgb(cos(t * M_PI / 3), cos(t * M_PI), t);
    double g = hue2rgb(cos(t * M_PI / 3 + 2 * M_PI / 3), cos(t * M_PI), t);
    double b = hue2rgb(cos(t * M_PI / 3 + 4 * M_PI / 3), cos(t * M_PI), t);
    return (int)(r * 255) << 16 | (int)(g * 255) << 8 | (int)(b * 255);
}

static void mandelbrot(double xmin, double xmax, double ymin, double ymax, int *image) {
    int y, x;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            double cx = xmin + x * (xmax - xmin) / WIDTH;
            double cy = ymin + y * (ymax - ymin) / HEIGHT;
            double zx = 0, zy = 0;
            int iteration;
            for (iteration = 0; iteration < MAX_ITERATIONS; iteration++) {
                double zx2 = zx * zx, zy2 = zy * zy;
                if (zx2 + zy2 > 4) break;
                zy = 2 * zx * zy + cy;
                zx = zx2 - zy2 + cx;
            }
            image[y * WIDTH + x] = palette(iteration);
        }
    }
}

int main() {
    int *image = malloc(WIDTH * HEIGHT * sizeof(int));
    double xmin = -2.0, xmax = 1.0, ymin = -1.0, ymax = 1.0;
    mandelbrot(xmin, xmax, ymin, ymax, image);
    FILE *fp = fopen("mandelbrot.ppm", "wb");
    fprintf(fp, "P6\n%d %d 255\n", WIDTH, HEIGHT);
    fwrite(image, WIDTH * HEIGHT * sizeof(int), 1, fp);
    fclose(fp);
    free(image);
    return 0;
}