//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITER 1000

void writePPM(const char *filename, unsigned char *image) {
    FILE *fp = fopen(filename, "wb");
    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    fwrite(image, 1, WIDTH * HEIGHT * 3, fp);
    fclose(fp);
}

void generateMandelbrot(unsigned char *image) {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            double real = (x - WIDTH / 2.0) * 4.0 / WIDTH; // Scale to -2 to 2
            double imag = (y - HEIGHT / 2.0) * 4.0 / HEIGHT; // Scale to -2 to 2
            double cReal = real;
            double cImag = imag;
            double zReal = 0, zImag = 0;
            int iter;

            // Mandelbrot iteration
            for (iter = 0; iter < MAX_ITER; iter++) {
                double zReal2 = zReal * zReal;
                double zImag2 = zImag * zImag;
                if (zReal2 + zImag2 > 4.0) break; // Escape condition

                zImag = 2 * zReal * zImag + cImag;
                zReal = zReal2 - zImag2 + cReal;
            }

            // Color based on the number of iterations
            int pixelIndex = (y * WIDTH + x) * 3;
            if (iter == MAX_ITER) {
                image[pixelIndex] = image[pixelIndex + 1] = image[pixelIndex + 2] = 0; // Black color for inside points
            } else {
                image[pixelIndex] = (iter % 256);     // Red component
                image[pixelIndex + 1] = (iter * 5) % 256;   // Green component
                image[pixelIndex + 2] = (iter * 10) % 256;  // Blue component
            }
        }
    }
}

int main() {
    unsigned char *image = (unsigned char *)malloc(WIDTH * HEIGHT * 3);
    if (!image) {
        fprintf(stderr, "Memory allocation failed!\n");
        return 1;
    }

    generateMandelbrot(image);
    writePPM("mandelbrot.ppm", image);

    free(image);
    printf("Mandelbrot set generated and saved as mandelbrot.ppm\n");
    return 0;
}