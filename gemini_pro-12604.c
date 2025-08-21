//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>

typedef struct {
    double x;
    double y;
} point_t;

typedef struct {
    point_t p1;
    point_t p2;
} line_t;

typedef struct {
    point_t p;
    double r;
} circle_t;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

int num_threads = 0;
int num_finished = 0;

void *worker(void *arg) {
    pthread_mutex_lock(&mutex);
    num_threads++;
    while (num_threads < 4) {
        pthread_cond_wait(&cond, &mutex);
    }
    pthread_mutex_unlock(&mutex);

    // Do some work

    pthread_mutex_lock(&mutex);
    num_finished++;
    if (num_finished == 4) {
        pthread_cond_broadcast(&cond);
    }
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    pthread_t threads[4];

    for (int i = 0; i < 4; i++) {
        pthread_create(&threads[i], NULL, worker, NULL);
    }

    // Wait for all threads to finish

    pthread_mutex_lock(&mutex);
    while (num_finished < 4) {
        pthread_cond_wait(&cond, &mutex);
    }
    pthread_mutex_unlock(&mutex);

    // Do something with the results

    return 0;
}