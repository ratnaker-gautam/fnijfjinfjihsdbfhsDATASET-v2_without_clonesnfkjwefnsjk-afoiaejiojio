//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITER 1000

void savePPM(const char *filename, unsigned char *img) {
    FILE *f = fopen(filename, "wb");
    fprintf(f, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    fwrite(img, 1, WIDTH * HEIGHT * 3, f);
    fclose(f);
}

void generateMandelbrot(unsigned char *img) {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            double zx = 0;
            double zy = 0;
            double cX = (x - WIDTH / 2.0) * 4.0 / WIDTH;
            double cY = (y - HEIGHT / 2.0) * 4.0 / HEIGHT;
            int iter = 0;
            while (zx * zx + zy * zy < 4 && iter < MAX_ITER) {
                double tmp = zx * zx - zy * zy + cX;
                zy = 2.0 * zx * zy + cY;
                zx = tmp;
                iter++;
            }
            
            // Color the pixel based on the number of iterations
            int pixelIndex = (x + y * WIDTH) * 3;
            int color = (iter % 256);
            img[pixelIndex] = color;     // R
            img[pixelIndex + 1] = color; // G
            img[pixelIndex + 2] = (iter > 0) ? 255 - color : 0; // B
        }
    }
}

int main() {
    unsigned char *img = (unsigned char *)malloc(WIDTH * HEIGHT * 3);
    if (!img) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }

    generateMandelbrot(img);
    savePPM("mandelbrot.ppm", img);

    free(img);
    printf("Mandelbrot fractal generated and saved as mandelbrot.ppm\n");
    return 0;
}