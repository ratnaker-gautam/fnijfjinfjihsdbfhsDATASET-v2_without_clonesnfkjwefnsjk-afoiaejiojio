//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>
#include <unistd.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITER 1000

// Function to determine the color based on iterations
int colorPalette(int iter) {
    // Simple color gradient
    return (iter % 256) * 65536 + (iter % 256) * 256 + (iter % 256);
}

// Function to generate and display the fractal
void generateMandelbrot() {
    unsigned char image[HEIGHT][WIDTH][3];
    double realMin = -2.0, realMax = 1.0;
    double imagMin = -1.5, imagMax = 1.5;

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double realPart = realMin + (realMax - realMin) * x / WIDTH;
            double imagPart = imagMin + (imagMax - imagMin) * y / HEIGHT;

            double complex z = 0.0 + 0.0 * I;
            double complex c = realPart + imagPart * I;
            int iter;

            for (iter = 0; iter < MAX_ITER; iter++) {
                if (cabs(z) > 2.0) {
                    break;
                }
                z = z * z + c;
            }

            int color = colorPalette(iter);
            image[y][x][0] = (color >> 16) & 0xFF; // Red
            image[y][x][1] = (color >> 8) & 0xFF;  // Green
            image[y][x][2] = color & 0xFF;          // Blue
        }
    }

    FILE *fp = fopen("mandelbrot.ppm", "wb");
    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            fwrite(image[y][x], 3, 1, fp);
        }
    }
    fclose(fp);
    printf("Fractal generated! Check mandelbrot.ppm\n");
}

int main() {
    printf("Welcome to the Mandelbrot Set Fractal Generator!\n");
    printf("Generating detailed fractal image... Please wait...\n");
    generateMandelbrot();
    printf("Fractal generation complete!\n");
    return 0;
}