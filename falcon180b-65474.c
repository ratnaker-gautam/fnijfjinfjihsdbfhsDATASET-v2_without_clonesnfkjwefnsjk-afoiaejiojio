//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM_THREADS 10
#define MAX_NUM_ITERATIONS 1000000

typedef struct {
    int id;
    int start_idx;
    int end_idx;
} thread_data_t;

void *thread_func(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    int start_idx = data->start_idx;
    int end_idx = data->end_idx;

    for (int i = start_idx; i <= end_idx; i++) {
        // Do some computation here
        int j;
        for (j = 0; j < MAX_NUM_ITERATIONS; j++) {
            int k;
            for (k = 0; k < MAX_NUM_ITERATIONS; k++) {
                int sum = i + j + k;
            }
        }
    }

    pthread_exit(NULL);
}

int main() {
    pthread_t threads[MAX_NUM_THREADS];
    thread_data_t data[MAX_NUM_THREADS];
    int num_threads = 0;

    int num_iterations = MAX_NUM_ITERATIONS / MAX_NUM_THREADS;

    for (int i = 0; i < MAX_NUM_THREADS; i++) {
        data[i].id = i;
        data[i].start_idx = i * num_iterations;
        data[i].end_idx = (i == MAX_NUM_THREADS - 1)? MAX_NUM_ITERATIONS : (i + 1) * num_iterations;

        int rc = pthread_create(&threads[i], NULL, thread_func, &data[i]);
        if (rc) {
            printf("Error: unable to create thread, %d\n", rc);
            exit(-1);
        }
        num_threads++;
    }

    for (int i = 0; i < num_threads; i++) {
        int rc = pthread_join(threads[i], NULL);
        if (rc) {
            printf("Error: unable to join thread, %d\n", rc);
            exit(-1);
        }
    }

    return 0;
}