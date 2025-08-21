//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 40
#define MAX_ITER 1000

// Function to print the Mandelbrot set
void drawMandelbrot(double x_min, double x_max, double y_min, double y_max) {
    double x, y, x0, y0;
    int iteration, color;

    for (int j = 0; j < HEIGHT; j++) {
        for (int i = 0; i < WIDTH; i++) {
            x0 = x_min + (x_max - x_min) * (i / (double)WIDTH);
            y0 = y_min + (y_max - y_min) * (j / (double)HEIGHT);
            x = 0.0;
            y = 0.0;
            iteration = 0;

            while (x*x + y*y <= 4 && iteration < MAX_ITER) {
                double xtemp = x*x - y*y + x0;
                y = 2*x*y + y0;
                x = xtemp;
                iteration++;
            }

            // Determine color based on the number of iterations
            if (iteration < MAX_ITER) {
                color = 255 * iteration / MAX_ITER; // Scale to 255
                printf("\033[38;5;%dm", color); // Set terminal color
                putchar('@');
            } else {
                printf("\033[38;5;0m"); // Set color to black
                putchar(' ');
            }
        }
        printf("\n"); // Newline for the next row
    }
    printf("\033[0m"); // Reset color
}

int main() {
    double x_min = -2.0;
    double x_max = 1.0;
    double y_min = -1.0;
    double y_max = 1.0;

    printf("Generating Mandelbrot set, please wait...\n");
    drawMandelbrot(x_min, x_max, y_min, y_max);

    return 0;
}