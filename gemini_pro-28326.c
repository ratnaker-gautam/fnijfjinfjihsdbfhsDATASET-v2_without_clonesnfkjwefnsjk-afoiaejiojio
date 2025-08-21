//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>
#include <math.h>
#include <time.h>
#include <pthread.h>

#define WIDTH 1024
#define HEIGHT 768

typedef struct {
    double complex c;
    int iterations;
} FractalPoint;

void *fractal_thread(void *arg) {
    FractalPoint *point = (FractalPoint *)arg;
    int iterations = 0;

    double complex z = 0;
    while (cabs(z) < 2 && iterations < point->iterations) {
        z = z * z + point->c;
        iterations++;
    }

    point->iterations = iterations;

    return NULL;
}

int main() {
    srand(time(NULL));

    // Create an array of fractal points
    FractalPoint points[WIDTH * HEIGHT];
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        points[i].c = ((double)rand() / RAND_MAX - 0.5) * 4 + ((double)rand() / RAND_MAX - 0.5) * 4i;
        points[i].iterations = 0;
    }

    // Create a thread pool
    pthread_t threads[8];
    for (int i = 0; i < 8; i++) {
        pthread_create(&threads[i], NULL, fractal_thread, &points[i * (WIDTH * HEIGHT / 8)]);
    }

    // Join the threads
    for (int i = 0; i < 8; i++) {
        pthread_join(threads[i], NULL);
    }

    // Write the fractal to a file
    FILE *fp = fopen("fractal.ppm", "w");
    fprintf(fp, "P3\n%d %d\n255\n", WIDTH, HEIGHT);
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        int color = (points[i].iterations * 255) / points[i].iterations;
        fprintf(fp, "%d %d %d ", color, color, color);
    }
    fclose(fp);

    return 0;
}