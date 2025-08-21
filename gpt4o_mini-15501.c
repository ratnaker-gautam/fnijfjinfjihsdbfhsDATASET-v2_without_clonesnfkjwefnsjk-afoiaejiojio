//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
#include <stdint.h>

#define WIDTH 1000
#define HEIGHT 1000
#define MAX_ITER 1000

void create_mandelbrot(uint8_t *image, int width, int height) {
    double x_scale = 3.0 / (width - 1);
    double y_scale = 2.0 / (height - 1);
  
    #pragma omp parallel for collapse(2)
    for (int x = 0; x < width; x++) {
        for (int y = 0; y < height; y++) {
            double cx = -2.0 + x * x_scale;
            double cy = -1.0 + y * y_scale;

            double zx = 0.0;
            double zy = 0.0;
            int iteration = 0;

            while (zx * zx + zy * zy < 4.0 && iteration < MAX_ITER) {
                double tmp = zx * zx - zy * zy + cx;
                zy = 2.0 * zx * zy + cy;
                zx = tmp;
                iteration++;
            }

            int color = (iteration == MAX_ITER) ? 0 : (iteration % 256);
            image[(y * width + x) * 3 + 0] = color; // Red
            image[(y * width + x) * 3 + 1] = color; // Green
            image[(y * width + x) * 3 + 2] = color; // Blue
        }
    }
}

void save_image(const char *filename, uint8_t *image, int width, int height) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        perror("Could not open file for writing");
        exit(EXIT_FAILURE);
    }

    fprintf(fp, "P6\n%d %d\n255\n", width, height);
    fwrite(image, 3, width * height, fp);
    fclose(fp);
}

int main() {
    uint8_t *image = (uint8_t *)malloc(WIDTH * HEIGHT * 3);
    if (!image) {
        perror("Failed to allocate memory for image");
        return EXIT_FAILURE;
    }

    create_mandelbrot(image, WIDTH, HEIGHT);
    save_image("mandelbrot.ppm", image, WIDTH, HEIGHT);
  
    free(image);
    return 0;
}