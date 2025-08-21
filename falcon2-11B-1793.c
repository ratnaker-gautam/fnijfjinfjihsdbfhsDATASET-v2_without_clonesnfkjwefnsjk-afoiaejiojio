//Falcon2-11B DATASET v1.0 Category: Fractal Generation ; Style: enthusiastic
#include <stdio.h>
#include <math.h>

// Function to calculate the mandelbrot set
int mandelbrot(int x, int y) {
    int n = 0;
    double c = 0.0;
    double xc = 0.0;
    double yc = 0.0;
    double zoom = 1;

    xc = x * zoom;
    yc = y * zoom;

    c = xc + yc * 0.01;

    while (fabs(c) < 2 && n < 1000) {
        double cc = c * c - xc;
        c = c * c - yc;
        n++;
    }

    if (n < 1000) {
        return 0;
    }
    else {
        return 1;
    }
}

int main() {
    int width = 1000;
    int height = 500;
    int zoom = 1;
    int max_iterations = 1000;

    int* pixels = (int*) malloc(width * height * sizeof(int));

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            pixels[y * width + x] = mandelbrot(x / zoom, y / zoom) * 255;
        }
    }

    FILE* fp = fopen("mandelbrot.ppm", "w");
    fprintf(fp, "P6\n%d %d\n255\n", width, height);

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            fprintf(fp, "%d ", pixels[y * width + x]);
        }
        fprintf(fp, "\n");
    }

    fclose(fp);

    free(pixels);

    return 0;
}