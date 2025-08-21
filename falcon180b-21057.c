//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 1000
#define COLOR_MAP_SIZE 256

int colorMap[COLOR_MAP_SIZE];
int index = 0;

void initColorMap() {
    for (int i = 0; i < COLOR_MAP_SIZE; i++) {
        double r = (double)i / COLOR_MAP_SIZE;
        double g = 0.5;
        double b = 1 - r;
        colorMap[i] = (int)(r * 255) << 16 | (int)(g * 255) << 8 | (int)(b * 255);
    }
}

int mandelbrot(double x, double y) {
    double real = 0, imag = 0;
    int iterations = 0;

    while (iterations < MAX_ITER && (real * real + imag * imag) <= 4) {
        double tempReal = real * real - imag * imag + x;
        imag = 2 * real * imag + y;
        real = tempReal;
        iterations++;
    }

    return iterations % COLOR_MAP_SIZE;
}

void drawMandelbrot(int x, int y, int width, int height) {
    double xMin = -2.0, xMax = 1.0, yMin = -1.5, yMax = 1.5;
    double xStep = (xMax - xMin) / width;
    double yStep = (yMax - yMin) / height;

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            double xValue = xMin + j * xStep;
            double yValue = yMin + i * yStep;
            int colorIndex = mandelbrot(xValue, yValue);

            if (colorIndex >= 0) {
                int color = colorMap[colorIndex];
                printf("\033[48;2;%d;%d;%dm ", (color >> 16) & 0xFF, (color >> 8) & 0xFF, color & 0xFF);
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    initColorMap();
    drawMandelbrot(0, 0, WIDTH, HEIGHT);

    return 0;
}