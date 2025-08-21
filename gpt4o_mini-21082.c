//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITER 1000

int mandelbrot(double real, double imag) {
    int n;
    double r = 0.0, i = 0.0;
    for (n = 0; n < MAX_ITER; n++) {
        double r2 = r * r;
        double i2 = i * i;
        
        if (r2 + i2 > 4.0) {
            break;
        }
        
        i = 2.0 * r * i + imag;
        r = r2 - i2 + real;
    }
    return n;
}

void generate_mandelbrot() {
    FILE *fp = fopen("mandelbrot.ppm", "w");
    if (!fp) {
        fprintf(stderr, "Unable to open file for writing.\n");
        exit(EXIT_FAILURE);
    }
    
    fprintf(fp, "P3\n%d %d\n255\n", WIDTH, HEIGHT);
    
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double real = (x - WIDTH / 2.0) * 4.0 / WIDTH;
            double imag = (y - HEIGHT / 2.0) * 4.0 / HEIGHT;
            int iteration = mandelbrot(real, imag);
            
            int r, g, b;
            if (iteration == MAX_ITER) {
                r = g = b = 0; // Black for points in the set
            } else {
                r = (iteration % 8) * 32; // Simple color mapping
                g = (iteration % 16) * 16; 
                b = (iteration % 32) * 8;  
            }
            
            fprintf(fp, "%d %d %d ", r, g, b);
        }
        fprintf(fp, "\n");
    }
    
    fclose(fp);
}

int main() {
    generate_mandelbrot();
    printf("Mandelbrot fractal generated as 'mandelbrot.ppm'\n");
    return 0;
}