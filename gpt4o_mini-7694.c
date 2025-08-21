//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITER 200

// Function to compute the color based on the number of iterations
unsigned char compute_color(int iterations) {
    return (unsigned char)(255 * iterations / MAX_ITER);
}

// Function to generate the Mandelbrot fractal
void generate_mandelbrot(unsigned char *image_data) {
    double min_re = -2.0, max_re = 1.0;
    double min_im = -1.5, max_im = 1.5;
    
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            double re = min_re + (max_re - min_re) * x / (WIDTH - 1);
            double im = min_im + (max_im - min_im) * y / (HEIGHT - 1);
            double c_re = re, c_im = im;
            int iterations = 0;

            while (iterations < MAX_ITER) {
                double re2 = re * re, im2 = im * im;

                if (re2 + im2 > 4.0) break;

                im = 2 * re * im + c_im;
                re = re2 - im2 + c_re;
                ++iterations;
            }

            unsigned char color = compute_color(iterations);
            image_data[(y * WIDTH + x) * 3 + 0] = color; // Red channel
            image_data[(y * WIDTH + x) * 3 + 1] = color; // Green channel
            image_data[(y * WIDTH + x) * 3 + 2] = color; // Blue channel
        }
    }
}

// Function to save the PPM image
void save_ppm(const char *filename, unsigned char *image_data) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        fprintf(stderr, "Error: Cannot open the file for writing\n");
        return;
    }

    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    fwrite(image_data, 3, WIDTH * HEIGHT, fp);
    fclose(fp);
}

// Main function
int main() {
    unsigned char *image_data = (unsigned char *)malloc(WIDTH * HEIGHT * 3);
    if (!image_data) {
        fprintf(stderr, "Error: Memory allocation failed\n");
        return 1;
    }

    generate_mandelbrot(image_data);
    save_ppm("mandelbrot.ppm", image_data);

    free(image_data);
    printf("Mandelbrot fractal generated successfully and saved as mandelbrot.ppm!\n");
    return 0;
}