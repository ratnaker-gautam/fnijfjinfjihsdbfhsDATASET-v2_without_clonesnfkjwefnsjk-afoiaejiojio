//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>
#include <math.h>

#define NUM_THREADS 5
#define MAX_X 500
#define MAX_Y 500
#define MAX_ITERATIONS 100

typedef struct {
    int x;
    int y;
    int iterations;
} point_t;

sem_t g_mutex;
sem_t g_cond;

void* thread_func(void* arg) {
    int id = *(int*) arg;
    int x = id * MAX_X / NUM_THREADS;
    int y = id * MAX_Y / NUM_THREADS;
    int iterations = 0;

    while (iterations < MAX_ITERATIONS) {
        sem_wait(&g_mutex);
        double real = x + (double) iterations / MAX_ITERATIONS * (MAX_X - x);
        double imag = y + (double) iterations / MAX_ITERATIONS * (MAX_Y - y);
        if (sqrt(pow(real, 2) + pow(imag, 2)) <= 2) {
            printf("Thread %d found a point in the Mandelbrot set at (%d,%d) after %d iterations.\n", id, x, y, iterations);
        }
        sem_post(&g_mutex);
        iterations++;
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int ids[NUM_THREADS];

    sem_init(&g_mutex, 0, 1);
    sem_init(&g_cond, 0, 0);

    for (int i = 0; i < NUM_THREADS; i++) {
        ids[i] = i;
        pthread_create(&threads[i], NULL, thread_func, &ids[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    sem_destroy(&g_mutex);
    sem_destroy(&g_cond);

    return 0;
}