//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_THREADS 4
#define MAX_VALUE 1000000

typedef struct {
    int thread_id;
    int start;
    int end;
} thread_data_t;

void *thread_func(void *arg) {
    thread_data_t *data = arg;
    int thread_id = data->thread_id;
    int start = data->start;
    int end = data->end;

    int sum = 0;
    for (int i = start; i <= end; i++) {
        sum += i;
    }

    printf("Thread %d computed sum: %d\n", thread_id, sum);
    pthread_exit(0);
}

int main() {
    int num_threads = NUM_THREADS;
    pthread_t threads[NUM_THREADS];
    thread_data_t data[NUM_THREADS];

    int max_value = MAX_VALUE;
    int num_items = max_value / num_threads;

    for (int i = 0; i < num_threads; i++) {
        data[i].thread_id = i + 1;
        data[i].start = i * num_items;
        data[i].end = (i + 1) * num_items - 1;
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, thread_func, &data[i]);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}