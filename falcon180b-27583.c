//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_NUM_THREADS 16
#define MAX_NUM_ITERATIONS 10000000

typedef struct {
    int start;
    int end;
} ThreadRange;

typedef struct {
    int id;
    int num_iterations;
} ThreadData;

void *thread_func(void *arg) {
    ThreadData *data = (ThreadData *) arg;
    int num_iterations = data->num_iterations;
    int start = data->id * num_iterations / MAX_NUM_THREADS;
    int end = (data->id + 1) * num_iterations / MAX_NUM_THREADS;

    for (int i = start; i < end; i++) {
        int sum = 0;
        for (int j = 0; j < 100; j++) {
            sum += sin(i * j);
        }
    }

    return NULL;
}

int main(int argc, char *argv[]) {
    int num_threads = MAX_NUM_THREADS;
    int num_iterations = MAX_NUM_ITERATIONS / num_threads;

    pthread_t threads[MAX_NUM_THREADS];
    ThreadData data[MAX_NUM_THREADS];

    for (int i = 0; i < num_threads; i++) {
        data[i].id = i;
        data[i].num_iterations = num_iterations;
        pthread_create(&threads[i], NULL, thread_func, &data[i]);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}