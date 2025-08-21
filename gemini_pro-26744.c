//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: asynchronous
#include <stdlib.h>
#include <stdio.h>
#include <pthread.h>
#include <math.h>
#include <complex.h>
#include <unistd.h>

typedef struct _FractalArgs {
    int x;
    int y;
    double scale;
    int max_iterations;
    int width;
    int height;
    int *output;
} FractalArgs;

void *generate_fractal(void *args) {
    FractalArgs *fractal_args = (FractalArgs *)args;
    double complex c = (fractal_args->x * fractal_args->scale / fractal_args->width) -
                       (fractal_args->scale / 2) + (fractal_args->y * fractal_args->scale / fractal_args->height) -
                       (fractal_args->scale / 2);
    double complex z = 0;
    int iteration = 0;
    while (cabs(z) <= 2 && iteration < fractal_args->max_iterations) {
        z = z * z + c;
        iteration++;
    }
    if (iteration == fractal_args->max_iterations) {
        fractal_args->output[fractal_args->y * fractal_args->width + fractal_args->x] = 0;
    } else {
        fractal_args->output[fractal_args->y * fractal_args->width + fractal_args->x] = iteration;
    }
    return NULL;
}

int main() {
    int width = 800;
    int height = 600;
    double scale = 4;
    int max_iterations = 256;
    int *output = malloc(width * height * sizeof(int));
    int num_threads = 4;
    pthread_t threads[num_threads];
    int x, y;
    for (x = 0; x < num_threads; x++) {
        for (y = 0; y < num_threads; y++) {
            FractalArgs *args = malloc(sizeof(FractalArgs));
            args->x = x * width / num_threads;
            args->y = y * height / num_threads;
            args->scale = scale;
            args->max_iterations = max_iterations;
            args->width = width;
            args->height = height;
            args->output = output;
            pthread_create(&threads[x * num_threads + y], NULL, generate_fractal, args);
        }
    }
    for (x = 0; x < num_threads; x++) {
        for (y = 0; y < num_threads; y++) {
            pthread_join(threads[x * num_threads + y], NULL);
        }
    }
    FILE *fp = fopen("fractal.ppm", "wb");
    fprintf(fp, "P3\n%d %d\n255\n", width, height);
    for (y = 0; y < height; y++) {
        for (x = 0; x < width; x++) {
            int color = (255 * output[y * width + x]) / max_iterations;
            fprintf(fp, "%d %d %d ", color, color, color);
        }
        fputc('\n', fp);
    }
    fclose(fp);
    free(output);
    return 0;
}