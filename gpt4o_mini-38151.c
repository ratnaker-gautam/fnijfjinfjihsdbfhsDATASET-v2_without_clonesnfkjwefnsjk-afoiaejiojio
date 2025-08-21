//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 1000

void drawFractal(double min_re, double max_re, double min_im, double max_im, char *filename) {
    FILE *image = fopen(filename, "wb");
    if (!image) {
        fprintf(stderr, "Error creating file.\n");
        exit(1);
    }

    fprintf(image, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    unsigned char *img = (unsigned char *)malloc(WIDTH * HEIGHT * 3);
    
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            double re = min_re + (max_re - min_re) * x / (WIDTH - 1);
            double im = min_im + (max_im - min_im) * y / (HEIGHT - 1);
            double complex c = re + im * I;
            double complex z = 0;
            int n;
            
            for (n = 0; n < MAX_ITER; n++) {
                if (cabs(z) > 2.0) break;
                z = z * z + c;
            }

            // Color based on the number of iterations
            int r, g, b;
            if (n == MAX_ITER) {
                r = g = b = 0; // Black for the set
            } else {
                r = (n % 256);
                g = (n * 5 % 256);
                b = (n * 10 % 256);
            }
            img[(x + y * WIDTH) * 3 + 0] = r; // red
            img[(x + y * WIDTH) * 3 + 1] = g; // green
            img[(x + y * WIDTH) * 3 + 2] = b; // blue
        }
    }

    fwrite(img, 1, WIDTH * HEIGHT * 3, image);
    free(img);
    fclose(image);
    printf("Fractal image '%s' generated successfully!\n", filename);
}

int main() {
    printf("Welcome to the C Fractal Generation Explorer!\n");
    printf("We're about to dive into the mesmerizing Mandelbrot Set...\n\n");
    
    double min_re = -2.0, max_re = 1.0;
    double min_im = -1.5, max_im = 1.5;
    
    char filename[] = "mandelbrot.ppm";
    drawFractal(min_re, max_re, min_im, max_im, filename);
    
    printf("Thank you for experiencing fractals with us! Check the '%s' file for your image.\n", filename);
    return 0;
}