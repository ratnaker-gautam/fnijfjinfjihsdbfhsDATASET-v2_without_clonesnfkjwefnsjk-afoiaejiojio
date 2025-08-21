//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITER 1000

void writePPM(const char *filename, unsigned char *image) {
    FILE *fp = fopen(filename, "w");
    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    fwrite(image, 1, WIDTH * HEIGHT * 3, fp);
    fclose(fp);
}

void mandelbrot() {
    unsigned char *image = (unsigned char *)malloc(WIDTH * HEIGHT * 3);
    if (!image) {
        fprintf(stderr, "Unable to allocate memory for the image.\n");
        return;
    }

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double real = (x - WIDTH / 2.0) * 4.0 / WIDTH;
            double imag = (y - HEIGHT / 2.0) * 4.0 / HEIGHT;

            double c_real = real;
            double c_imag = imag;

            int iteration;
            for (iteration = 0; iteration < MAX_ITER; iteration++) {
                double r2 = c_real * c_real;
                double i2 = c_imag * c_imag;
                if (r2 + i2 > 4.0) break;

                c_imag = 2 * c_real * c_imag + imag;
                c_real = r2 - i2 + real;
            }

            int pixel_index = (y * WIDTH + x) * 3;
            if (iteration == MAX_ITER) {
                image[pixel_index] = 0;
                image[pixel_index + 1] = 0;
                image[pixel_index + 2] = 0; // Black for points in the set
            } else {
                image[pixel_index] = 255 * (iteration % 256);
                image[pixel_index + 1] = 255 * (iteration % 128);
                image[pixel_index + 2] = 255 * (iteration % 64); // Gradient colors
            }
        }
    }

    writePPM("mandelbrot.ppm", image);
    free(image);
    printf("Mandelbrot set generated and saved as mandelbrot.ppm\n");
}

int main() {
    printf("Generating Mandelbrot Set...\n");
    mandelbrot();

    return 0;
}