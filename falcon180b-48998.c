//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_ITER 1000

// Function to calculate the Mandelbrot fractal
int mandelbrot(double x, double y) {
    int iter = 0;
    double zx = 0, zy = 0;
    while (iter < MAX_ITER && (zx * zx + zy * zy) <= 4) {
        double temp = zx * zx - zy * zy + x;
        zy = 2 * zx * zy + y;
        zx = temp;
        iter++;
    }
    return iter;
}

// Function to generate the fractal image
void generate_fractal(int width, int height, double xmin, double xmax, double ymin, double ymax) {
    FILE *fp = fopen("fractal.ppm", "wb");
    if (!fp) {
        printf("Error: Cannot create file fractal.ppm\n");
        exit(1);
    }

    fprintf(fp, "P6\n%d %d\n255\n", width, height);

    double xinc = (xmax - xmin) / width;
    double yinc = (ymax - ymin) / height;

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            double cx = xmin + x * xinc;
            double cy = ymin + y * yinc;
            int color = mandelbrot(cx, cy) % 8;
            fprintf(fp, "%c", "0123456789ABCDEF"[color]);
        }
    }

    fclose(fp);
    printf("Fractal image generated successfully!\n");
}

int main() {
    srand(time(NULL));

    int width = 800;
    int height = 600;
    double xmin = -2.0;
    double xmax = 1.0;
    double ymin = -1.5;
    double ymax = 1.5;

    generate_fractal(width, height, xmin, xmax, ymin, ymax);

    return 0;
}