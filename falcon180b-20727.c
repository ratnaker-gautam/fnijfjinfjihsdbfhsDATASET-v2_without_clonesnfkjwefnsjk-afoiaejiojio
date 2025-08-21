//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function for generating Mandelbrot fractal
void mandelbrot(int max_iterations, int width, int height, double xmin, double xmax, double ymin, double ymax) {
    int i, j;
    double x, y, zx, zy, c;
    char buffer[3];

    FILE *fp = fopen("mandelbrot.ppm", "wb");
    if (fp == NULL) {
        printf("Could not create file.\n");
        exit(1);
    }

    fprintf(fp, "P6\n%d %d\n255\n", width, height);

    for (i = 0; i < height; i++) {
        y = ymin + (double)i * (ymax - ymin) / (height - 1);
        for (j = 0; j < width; j++) {
            x = xmin + (double)j * (xmax - xmin) / (width - 1);
            zx = zy = 0;
            c = x + y * 1i;
            int iterations = 0;

            while (iterations < max_iterations && zx*zx + zy*zy < 4) {
                zx = zx*zx - zy*zy + c;
                zy = 2*zx*zy + c;
                iterations++;
            }

            if (iterations == max_iterations) {
                fprintf(fp, "000");
            } else {
                int color = iterations % 8;
                sprintf(buffer, "%02X", color);
                fprintf(fp, "%s", buffer);
            }
        }
    }

    fclose(fp);
}

int main() {
    int max_iterations, width, height;
    double xmin, xmax, ymin, ymax;

    printf("Enter the maximum number of iterations: ");
    scanf("%d", &max_iterations);

    printf("Enter the width of the image: ");
    scanf("%d", &width);

    printf("Enter the height of the image: ");
    scanf("%d", &height);

    printf("Enter the x-axis minimum value: ");
    scanf("%lf", &xmin);

    printf("Enter the x-axis maximum value: ");
    scanf("%lf", &xmax);

    printf("Enter the y-axis minimum value: ");
    scanf("%lf", &ymin);

    printf("Enter the y-axis maximum value: ");
    scanf("%lf", &ymax);

    mandelbrot(max_iterations, width, height, xmin, xmax, ymin, ymax);

    return 0;
}