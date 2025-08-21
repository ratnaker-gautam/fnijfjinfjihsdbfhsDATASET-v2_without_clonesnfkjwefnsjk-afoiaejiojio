//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITER 1000

void writePPM(const char *filename, unsigned char *image) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        fprintf(stderr, "Error opening file %s\n", filename);
        exit(1);
    }
    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    fwrite(image, sizeof(unsigned char), WIDTH * HEIGHT * 3, fp);
    fclose(fp);
}

int mandelbrot(double real, double imag) {
    double r = 0.0, i = 0.0;
    int n;
    for (n = 0; n < MAX_ITER; n++) {
        double r2 = r * r;
        double i2 = i * i;
        if (r2 + i2 > 4.0) break;
        i = 2.0 * r * i + imag;
        r = r2 - i2 + real;
    }
    return n;
}

unsigned char *createMandelbrotImage() {
    unsigned char *image = malloc(WIDTH * HEIGHT * 3);
    if (!image) {
        fprintf(stderr, "Failed to allocate memory for image.\n");
        exit(1);
    }

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double real = (x - WIDTH / 2.0) / (WIDTH / 4.0);
            double imag = (y - HEIGHT / 2.0) / (HEIGHT / 4.0);
            int n = mandelbrot(real, imag);

            // Color mapping
            unsigned char color[3];
            if (n == MAX_ITER) {
                color[0] = 0; // Black
                color[1] = 0;
                color[2] = 0;
            } else {
                color[0] = (n % 256); // Red component
                color[1] = (n * 2 % 256); // Green component
                color[2] = (n * 3 % 256); // Blue component
            }

            int pixelIndex = (y * WIDTH + x) * 3;
            image[pixelIndex] = color[0];
            image[pixelIndex + 1] = color[1];
            image[pixelIndex + 2] = color[2];
        }
    }
    return image;
}

int main() {
    unsigned char *image = createMandelbrotImage();
    writePPM("mandelbrot.ppm", image);
    free(image);
    printf("Mandelbrot fractal generated successfully as mandelbrot.ppm\n");
    return 0;
}