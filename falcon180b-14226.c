//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>

#define MAX_THREADS 4
#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000

typedef struct {
    int x, y;
} Point;

void *generate_fractal(void *arg) {
    int thread_id = *(int *) arg;
    int start_x = thread_id * WIDTH / MAX_THREADS;
    int end_x = (thread_id + 1) * WIDTH / MAX_THREADS;

    for (int x = start_x; x < end_x; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            Point c = {x, y};
            int iterations = mandelbrot_iterations(&c);

            if (iterations == MAX_ITERATIONS) {
                putpixel(x, y, 0);
            } else {
                putpixel(x, y, iterations % 8);
            }
        }
    }

    return NULL;
}

int mandelbrot_iterations(Point *c) {
    double real = 0, imag = 0;
    int iterations = 0;

    while (iterations < MAX_ITERATIONS && pow(real, 2) + pow(imag, 2) <= 4) {
        double temp_real = real * real - imag * imag + 0.1;
        imag = 2 * real * imag + 1;
        real = temp_real;
        iterations++;
    }

    return iterations;
}

void putpixel(int x, int y, int color) {
    // Implement your own function to put a pixel on the screen
}

int main() {
    pthread_t threads[MAX_THREADS];

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, generate_fractal, (void *) &i);
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}