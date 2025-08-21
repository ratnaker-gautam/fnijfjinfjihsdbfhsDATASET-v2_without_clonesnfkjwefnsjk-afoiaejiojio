//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITER 1000

void generate_fractal(int *image, double min_real, double max_real,
                      double min_imag, double max_imag) {
    double real_factor = (max_real - min_real) / WIDTH;
    double imag_factor = (max_imag - min_imag) / HEIGHT;

    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            double complex z = 0; 
            double complex c = min_real + x * real_factor + 
                              (min_imag + y * imag_factor) * I;

            int iteration = 0;

            while (cabs(z) < 2 && iteration < MAX_ITER) {
                z = cpow(z, 2) + c;
                iteration++;
            }

            if (iteration == MAX_ITER) {
                image[y * WIDTH + x] = 0; // Black
            } else {
                image[y * WIDTH + x] = (iteration % 256); // Gradient effect
            }
        }
    }
}

void save_image(const char *filename, int *image) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        fprintf(stderr, "Error opening file for writing\n");
        exit(1);
    }

    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        unsigned char color[3];
        color[0] = image[i];  // Red channel
        color[1] = 0;         // Green channel
        color[2] = 255 - image[i]; // Blue channel
        fwrite(color, 1, 3, fp);
    }

    fclose(fp);
}

int main() {
    int *image = (int*) malloc(WIDTH * HEIGHT * sizeof(int));
    if (!image) {
        fprintf(stderr, "Memory allocation error\n");
        return 1;
    }

    double min_real = -2.0;
    double max_real = 2.0;
    double min_imag = -2.0;
    double max_imag = 2.0;

    generate_fractal(image, min_real, max_real, min_imag, max_imag);
    save_image("fractal.ppm", image);

    free(image);
    printf("Fractal image generated successfully as 'fractal.ppm'\n");
    return 0;
}