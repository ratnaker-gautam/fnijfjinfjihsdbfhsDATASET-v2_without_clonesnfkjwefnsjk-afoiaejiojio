//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>
#include <pthread.h>
#include <string.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 256

typedef struct {
    int x;
    int y;
    int iterations;
} pixel_t;

pixel_t *pixels;
int iterations = MAX_ITERATIONS;

void *fractal_generator(void *arg) {
    pixel_t *pixel = (pixel_t *)arg;
    double complex z = 0;
    double complex c = pixel->x / (double)WIDTH * 4 - 2 + (pixel->y / (double)HEIGHT * 4 - 2) * I;
    int n;
    for (n = 0; n < iterations; n++) {
        z = z * z + c;
        if (cabs(z) > 2) {
            break;
        }
    }
    pixel->iterations = n;
    return NULL;
}

void save_fractal() {
    FILE *fp = fopen("fractal.ppm", "w");
    fprintf(fp, "P3\n%d %d\n255\n", WIDTH, HEIGHT);
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int r = pixels[y * WIDTH + x].iterations * 255 / iterations;
            int g = 255 - r;
            int b = 0;
            fprintf(fp, "%d %d %d ", r, g, b);
        }
        fprintf(fp, "\n");
    }
    fclose(fp);
}

int main(int argc, char **argv) {
    if (argc > 1) {
        iterations = atoi(argv[1]);
    }
    pixels = malloc(sizeof(pixel_t) * WIDTH * HEIGHT);
    pthread_t threads[8];
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            pixels[y * WIDTH + x].x = x;
            pixels[y * WIDTH + x].y = y;
            pthread_create(&threads[y % 8], NULL, fractal_generator, &pixels[y * WIDTH + x]);
        }
    }
    for (int i = 0; i < 8; i++) {
        pthread_join(threads[i], NULL);
    }
    save_fractal();
    free(pixels);
    return 0;
}