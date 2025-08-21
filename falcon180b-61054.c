//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: multi-threaded
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITERATIONS 1000
#define THREADS 4

void *generate_fractal(void *arg) {
    int thread_id = *(int *) arg;
    int start_x = thread_id * WIDTH / THREADS;
    int end_x = (thread_id + 1) * WIDTH / THREADS;

    for (int x = start_x; x < end_x; x++) {
        double c_re = x / WIDTH * 4 - 2;
        double c_im = 0;
        int iterations = 0;

        while (iterations < MAX_ITERATIONS && pow(c_re, 2) + pow(c_im, 2) < 4) {
            double temp_re = pow(c_re, 2) - c_im + 0.28;
            double temp_im = 2 * c_re * c_im + 0.01;

            c_re = temp_re;
            c_im = temp_im;

            iterations++;
        }

        int color = iterations % 8;

        if (color == 0) {
            printf("  ");
        } else {
            printf("%c", 219 + color);
        }
    }

    return NULL;
}

int main() {
    pthread_t threads[THREADS];

    for (int i = 0; i < THREADS; i++) {
        pthread_create(&threads[i], NULL, generate_fractal, (void *) &i);
    }

    for (int i = 0; i < THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}