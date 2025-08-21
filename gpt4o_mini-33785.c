//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITER 100

typedef struct {
    uint8_t r, g, b;
} Color;

Color create_color(int iter) {
    Color color;
    if (iter == MAX_ITER) {
        color.r = color.g = color.b = 0; // Black for points inside the set
    } else {
        color.r = (iter % 256); // Color gradient
        color.g = (iter * 2) % 256;
        color.b = (iter * 5) % 256;
    }
    return color;
}

void save_ppm(const char *filename, uint8_t *buffer) {
    FILE *fp = fopen(filename, "wb");
    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    fwrite(buffer, sizeof(uint8_t), WIDTH * HEIGHT * 3, fp);
    fclose(fp);
}

void mandelbrot(uint8_t *image) {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            double a = (x - WIDTH / 2.0) * 4.0 / WIDTH;
            double b = (y - HEIGHT / 2.0) * 4.0 / HEIGHT;
            double ca = a, cb = b;
            int iter;

            for (iter = 0; iter < MAX_ITER; iter++) {
                double aa = a * a - b * b;
                double bb = 2 * a * b;
                a = aa + ca;
                b = bb + cb;

                if (fabs(a + b) > 16) break;
            }

            Color color = create_color(iter);
            int pixel_index = (y * WIDTH + x) * 3;
            image[pixel_index + 0] = color.r;
            image[pixel_index + 1] = color.g;
            image[pixel_index + 2] = color.b;
        }
    }
}

int main() {
    uint8_t *image = malloc(WIDTH * HEIGHT * 3);
    if (!image) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }

    mandelbrot(image);
    save_ppm("mandelbrot.ppm", image);
    free(image);

    printf("Mandelbrot fractal generated: mandelbrot.ppm\n");
    return 0;
}