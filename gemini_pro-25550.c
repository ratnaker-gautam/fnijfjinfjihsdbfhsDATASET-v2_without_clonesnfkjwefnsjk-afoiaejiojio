//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: grateful
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600

typedef struct {
    double re;
    double im;
} complex_t;

typedef struct {
    int iterations;
    int color;
} fractal_t;


// generate a fractal image
void generate_fractal(fractal_t *fractal, double min_re, double max_re, double min_im, double max_im) {
    
    double scale_re = (max_re - min_re) / WIDTH;
    double scale_im = (max_im - min_im) / HEIGHT;
    
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            complex_t c;
            c.re = min_re + x * scale_re;
            c.im = min_im + y * scale_im;
            
            complex_t z;
            z.re = 0;
            z.im = 0;
            
            int iterations = 0;
            while (z.re * z.re + z.im * z.im < 4 && iterations < fractal->iterations) {
                double temp = z.re * z.re - z.im * z.im + c.re;
                z.im = 2 * z.re * z.im + c.im;
                z.re = temp;
                iterations++;
            }
            
            fractal->color = iterations * 255 / fractal->iterations;
        }
    }
}

// save the fractal image to a file
void save_fractal(fractal_t *fractal, const char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        perror("fopen");
        exit(1);
    }
    
    fprintf(fp, "P5\n%d %d\n255\n", WIDTH, HEIGHT);
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            fputc(fractal->color, fp);
        }
    }
    
    fclose(fp);
}

// main function
int main(int argc, char **argv) {
  
    fractal_t fractal;
    fractal.iterations = 100;
    fractal.color = 0;
    
    generate_fractal(&fractal, -2.0, 1.0, -1.5, 1.5);
    save_fractal(&fractal, "fractal.pgm");
    
    return 0;
}