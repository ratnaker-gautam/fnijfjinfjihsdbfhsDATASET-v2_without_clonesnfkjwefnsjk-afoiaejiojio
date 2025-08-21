//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>
#include <pthread.h>

#define WIDTH 1024
#define HEIGHT 768
#define MAX_ITERATIONS 1000

static double complex c;
static int iterations[HEIGHT][WIDTH];

static void *fractal_thread(void *arg) {
    int y = (int)arg;

    for (int x = 0; x < WIDTH; x++) {
        double complex z = 0;
        int n = 0;

        while (cabs(z) < 2 && n < MAX_ITERATIONS) {
            z = z * z + c;
            n++;
        }

        iterations[y][x] = n;
    }

    return NULL;
}

int main() {
    c = -0.7269 + 0.1889i;

    pthread_t threads[HEIGHT];

    for (int y = 0; y < HEIGHT; y++) {
        pthread_create(&threads[y], NULL, fractal_thread, (void *)y);
    }

    for (int y = 0; y < HEIGHT; y++) {
        pthread_join(threads[y], NULL);
    }

    FILE *fp = fopen("fractal.ppm", "w");
    fprintf(fp, "P3\n%d %d\n255\n", WIDTH, HEIGHT);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int n = iterations[y][x];
            fprintf(fp, "%d %d %d\n", n, n, n);
        }
    }

    fclose(fp);

    return 0;
}