//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>
#include <pthread.h>

#define MANDELBROT_MAX_ITERATIONS 10000

typedef struct {
    double min_real;
    double max_real;
    double min_imag;
    double max_imag;
    int width;
    int height;
    int max_iterations;
    int *pixels;
} MandelbrotContext;

void *mandelbrot_thread(void *context) {
    MandelbrotContext *ctx = (MandelbrotContext *)context;
    double real_step = (ctx->max_real - ctx->min_real) / ctx->width;
    double imag_step = (ctx->max_imag - ctx->min_imag) / ctx->height;

    for (int y = 0; y < ctx->height; y++) {
        for (int x = 0; x < ctx->width; x++) {
            double real = ctx->min_real + x * real_step;
            double imag = ctx->min_imag + y * imag_step;
            double complex z = real + imag * I;
            int iterations = 0;

            while (cabs(z) < 2 && iterations < ctx->max_iterations) {
                z = z * z + real + imag * I;
                iterations++;
            }

            ctx->pixels[y * ctx->width + x] = iterations;
        }
    }

    return NULL;
}

int main(int argc, char **argv) {
    int num_threads = 4;
    int width = 512;
    int height = 512;
    int max_iterations = MANDELBROT_MAX_ITERATIONS;

    MandelbrotContext ctx = {
        .min_real = -2.0,
        .max_real = 1.0,
        .min_imag = -1.2,
        .max_imag = 1.2,
        .width = width,
        .height = height,
        .max_iterations = max_iterations,
        .pixels = malloc(width * height * sizeof(int)),
    };

    pthread_t threads[num_threads];
    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, mandelbrot_thread, &ctx);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    // Write the pixel data to a file
    FILE *fp = fopen("mandelbrot.ppm", "wb");
    fprintf(fp, "P3\n%d %d\n255\n", width, height);
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int iterations = ctx.pixels[y * width + x];
            int brightness = 255 * iterations / max_iterations;
            fprintf(fp, "%d %d %d ", brightness, brightness, brightness);
        }
    }
    fclose(fp);

    return 0;
}