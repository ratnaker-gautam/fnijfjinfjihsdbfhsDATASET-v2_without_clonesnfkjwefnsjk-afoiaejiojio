//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: multi-threaded
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITER 1000
#define NUM_THREADS 4

struct thread_data {
    int thread_id;
    int start_row;
    int end_row;
};

void *generate_fractal(void *arg) {
    struct thread_data *data = (struct thread_data *) arg;
    int thread_id = data->thread_id;
    int start_row = data->start_row;
    int end_row = data->end_row;

    for (int row = start_row; row < end_row; ++row) {
        for (int col = 0; col < WIDTH; ++col) {
            double x = (double) col / WIDTH * 3.0;
            double y = (double) row / HEIGHT * 2.0 - 1.5;

            int iter = 0;
            double zx = 0.0, zy = 0.0;
            while (iter < MAX_ITER && zx * zx + zy * zy < 4.0) {
                double tmp = zx * zx - zy * zy + x;
                zy = 2.0 * zx * zy + y;
                zx = tmp;
                ++iter;
            }

            if (iter == MAX_ITER) {
                printf("%d,%d: %d\n", thread_id, row, iter);
            }
        }
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    struct thread_data data[NUM_THREADS];

    srand(time(NULL));

    for (int i = 0; i < NUM_THREADS; ++i) {
        data[i].thread_id = i;
        data[i].start_row = i * HEIGHT / NUM_THREADS;
        data[i].end_row = (i + 1) * HEIGHT / NUM_THREADS;

        pthread_create(&threads[i], NULL, generate_fractal, &data[i]);
    }

    for (int i = 0; i < NUM_THREADS; ++i) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}