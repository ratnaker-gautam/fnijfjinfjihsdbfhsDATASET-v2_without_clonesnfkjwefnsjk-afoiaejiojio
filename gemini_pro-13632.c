//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: beginner-friendly
#include <stdio.h>
#include <math.h>

// Function to calculate the Mandelbrot set
int mandelbrot(double x0, double y0, int max_iter) {
    double x = x0;
    double y = y0;
    int iter = 0;

    while (iter < max_iter && (x*x + y*y) < 4) {
        double xtemp = x*x - y*y + x0;
        y = 2*x*y + y0;
        x = xtemp;
        iter++;
    }

    return iter;
}

// Function to print the Mandelbrot set to a text file
void print_mandelbrot(int width, int height, int max_iter) {
    FILE *fp = fopen("mandelbrot.txt", "w");

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            double x0 = (x - width/2.0) / (width/4.0);
            double y0 = (y - height/2.0) / (height/4.0);
            int iter = mandelbrot(x0, y0, max_iter);

            if (iter == max_iter) {
                fprintf(fp, " ");
            } else {
                fprintf(fp, "%c", iter % 10 + '0');
            }
        }
        fprintf(fp, "\n");
    }

    fclose(fp);
}

int main() {
    int width = 800;
    int height = 600;
    int max_iter = 100;

    print_mandelbrot(width, height, max_iter);

    return 0;
}