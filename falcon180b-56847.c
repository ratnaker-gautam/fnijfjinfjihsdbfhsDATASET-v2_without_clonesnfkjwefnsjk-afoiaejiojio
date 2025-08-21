//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000
#define THREAD_COUNT 4

typedef struct {
    int x, y;
    int thread_id;
} thread_data_t;

void* thread_function(void* arg) {
    thread_data_t* data = (thread_data_t*) arg;
    int x = data->x;
    int y = data->y;
    int thread_id = data->thread_id;

    int iterations = 0;
    while (iterations < MAX_ITERATIONS && x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        double real = x;
        double imag = y;
        double real_new, imag_new;

        real_new = real * real - imag * imag + (double) rand() / RAND_MAX;
        imag_new = 2 * real * imag + (double) rand() / RAND_MAX;

        x = (int) real_new;
        y = (int) imag_new;

        iterations++;
    }

    return NULL;
}

int main() {
    srand(time(NULL));

    pthread_t threads[THREAD_COUNT];
    thread_data_t data[THREAD_COUNT];

    for (int i = 0; i < THREAD_COUNT; i++) {
        data[i].x = rand() % WIDTH;
        data[i].y = rand() % HEIGHT;
        data[i].thread_id = i;

        pthread_create(&threads[i], NULL, thread_function, &data[i]);
    }

    for (int i = 0; i < THREAD_COUNT; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}