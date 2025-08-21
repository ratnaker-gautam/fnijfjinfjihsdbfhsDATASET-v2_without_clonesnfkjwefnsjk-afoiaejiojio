//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: invasive
#include <stdlib.h>
#include <stdio.h>
#include <complex.h>
#include <pthread.h>

typedef struct {
    double complex c;
    size_t iter;
} point_t;

typedef struct {
    size_t width;
    size_t height;
    double complex c_min;
    double complex c_max;
} fractal_t;

// Custom color palette
typedef struct {
    double r;
    double g;
    double b;
} color_t;

color_t palette[] = {
    {   0.0,   0.0,   0.0 },
    { 255.0,  255.0,  255.0 },
    { 255.0,   0.0,   0.0 },
    {   0.0, 255.0,   0.0 },
    {   0.0,   0.0, 255.0 },
    { 255.0, 255.0,   0.0 },
    { 255.0,   0.0, 255.0 },
    {   0.0, 255.0, 255.0 }
};

static inline color_t get_color(size_t iter)
{
    size_t index = iter % (sizeof(palette) / sizeof(palette[0]));
    return palette[index];
}

static inline size_t mandelbrot(double complex c, size_t max_iter)
{
    double complex z = 0;
    for (size_t i = 0; i < max_iter; i++) {
        z = z * z + c;
        if (cabs(z) >= 2.0)
            return i;
    }
    return max_iter;
}

void* generate_fractal(void* arg)
{
    fractal_t* fractal = (fractal_t*)arg;

    size_t x0 = fractal->width / 2;
    size_t y0 = fractal->height / 2;

    for (size_t y = 0; y < fractal->height; y++) {
        for (size_t x = 0; x < fractal->width; x++) {
            double cx = ((double)x - x0) / fractal->width * (creal(fractal->c_max) - creal(fractal->c_min)) + creal(fractal->c_min);
            double cy = ((double)y - y0) / fractal->height * (cimag(fractal->c_max) - cimag(fractal->c_min)) + cimag(fractal->c_min);
            double complex c = cx + cy * I;
            point_t point = { c, mandelbrot(c, 255) };

            // Write the point to a file
            FILE* f = fopen("fractal.txt", "a");
            if (f == NULL) {
                perror("fopen");
                exit(EXIT_FAILURE);
            }
            fprintf(f, "%zu %zu %zu\n", x, y, point.iter);
            fclose(f);
        }
    }

    return NULL;
}

int main(int argc, char** argv)
{
    if (argc != 5) {
        fprintf(stderr, "Usage: %s width height x_min y_min\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Parse the command line arguments
    size_t width = atoi(argv[1]);
    size_t height = atoi(argv[2]);
    double x_min = atof(argv[3]);
    double y_min = atof(argv[4]);
    double complex c_min = x_min + y_min * I;
    double complex c_max = x_min + height / width * y_min * I;

    // Create the fractal struct
    fractal_t fractal = { width, height, c_min, c_max };

    // Create a thread pool
    pthread_t* threads = malloc(sizeof(pthread_t) * 4);
    if (threads == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }

    // Create the threads
    for (size_t i = 0; i < 4; i++) {
        if (pthread_create(&threads[i], NULL, generate_fractal, (void*)&fractal) != 0) {
            perror("pthread_create");
            exit(EXIT_FAILURE);
        }
    }

    // Join the threads
    for (size_t i = 0; i < 4; i++) {
        if (pthread_join(threads[i], NULL) != 0) {
            perror("pthread_join");
            exit(EXIT_FAILURE);
        }
    }

    // Free the thread pool
    free(threads);

    return EXIT_SUCCESS;
}