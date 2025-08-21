//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_ITERATIONS 1000

// Function to calculate the distance between two points
float distance(float x1, float y1, float x2, float y2) {
    float dx = x2 - x1;
    float dy = y2 - y1;
    return sqrt(dx * dx + dy * dy);
}

// Function to generate a fractal using the Mandelbrot set formula
void generate_fractal(float x1, float y1, float x2, float y2, int width, int height, char *filename) {
    float xmin = x1;
    float xmax = x2;
    float ymin = y1;
    float ymax = y2;
    float xstep = (xmax - xmin) / width;
    float ystep = (ymax - ymin) / height;

    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        printf("Error: Could not open file '%s'\n", filename);
        exit(1);
    }

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            float cx = xmin + x * xstep;
            float cy = ymin + y * ystep;
            float zx = 0;
            float zy = 0;
            int iterations = 0;

            while (iterations < MAX_ITERATIONS && (zx * zx + zy * zy) < 4) {
                float temp = zx * zx - zy * zy + cx;
                zy = 2 * zx * zy + cy;
                zx = temp;
                iterations++;
            }

            if (iterations == MAX_ITERATIONS) {
                fputc(0, fp);
            } else {
                fputc(iterations % 8, fp);
            }
        }
    }

    fclose(fp);
}

int main() {
    float x1 = -2.0;
    float y1 = -1.5;
    float x2 = 1.0;
    float y2 = 1.5;
    int width = 800;
    int height = 600;
    char filename[20] = "fractal.bmp";

    generate_fractal(x1, y1, x2, y2, width, height, filename);

    printf("Fractal generated and saved to file '%s'\n", filename);

    return 0;
}