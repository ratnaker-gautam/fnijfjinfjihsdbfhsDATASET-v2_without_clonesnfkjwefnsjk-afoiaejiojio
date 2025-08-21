//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000
#define NUM_THREADS 4

typedef struct {
    int x, y;
} Point;

void generate_fractal(int thread_id, int num_threads) {
    int start_x = thread_id * WIDTH / num_threads;
    int end_x = (thread_id + 1) * WIDTH / num_threads;

    for (int x = start_x; x < end_x; x++) {
        double c_re = (double)x / WIDTH * 4 - 2;
        double c_im = 0;

        int iterations = 0;
        while (iterations < MAX_ITERATIONS && pow(c_re, 2) + pow(c_im, 2) < 4) {
            double temp_re = c_re * c_re - c_im * c_im + (double)x / WIDTH * 4 - 2;
            double temp_im = 2 * c_re * c_im + 1;

            c_re = temp_re;
            c_im = temp_im;

            iterations++;
        }

        if (iterations == MAX_ITERATIONS) {
            printf("Thread %d: Point (%d, %d) is in the Mandelbrot set.\n", thread_id, x, HEIGHT - 1);
        } else {
            int y = HEIGHT - 1 - iterations * (HEIGHT - 1) / MAX_ITERATIONS;
            printf("Thread %d: Point (%d, %d) is not in the Mandelbrot set.\n", thread_id, x, y);
        }
    }
}

int main() {
    srand(time(NULL));

    pthread_t threads[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, (void *(*)(void *))generate_fractal, (void *)i);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}