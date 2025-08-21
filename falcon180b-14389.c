//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 1000
#define MAX_COLOR 255

int mandelbrot(double x, double y) {
    double real = 0, imag = 0;
    int iter = 0;

    while (iter < MAX_ITER && pow(real, 2) + pow(imag, 2) < 4) {
        double temp_real = real * real - imag * imag + x;
        imag = 2 * real * imag + y;
        real = temp_real;
        iter++;
    }

    return iter % MAX_COLOR;
}

void generate_pixel_art(char* filename) {
    FILE* fp = fopen(filename, "wb");
    if (!fp) {
        printf("Error: cannot create file %s\n", filename);
        exit(1);
    }

    fprintf(fp, "P6\n%d %d\n%d\n", WIDTH, HEIGHT, MAX_COLOR);

    double xmin = -2.0, ymin = -1.5;
    double xmax = 1.0, ymax = 1.5;
    double dx = (xmax - xmin) / WIDTH;
    double dy = (ymax - ymin) / HEIGHT;

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double cx = xmin + x * dx;
            double cy = ymin + y * dy;
            int color = mandelbrot(cx, cy);

            fprintf(fp, "%d ", color);
        }
    }

    fclose(fp);
}

int main() {
    char filename[100] = "mandelbrot.png";
    generate_pixel_art(filename);
    printf("Mandelbrot set generated and saved as %s\n", filename);

    return 0;
}