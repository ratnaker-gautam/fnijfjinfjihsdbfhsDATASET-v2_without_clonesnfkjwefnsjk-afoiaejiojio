//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_SIZE 1000000
#define MAX_THREADS 8

typedef struct {
    int id;
    int start;
    int end;
} thread_data_t;

void *thread_func(void *arg) {
    thread_data_t *data = arg;
    int start = data->start;
    int end = data->end;
    int sum = 0;

    for (int i = start; i <= end; i++) {
        sum += i;
    }

    pthread_exit((void*)sum);
}

int main() {
    int num_threads = MAX_THREADS;
    pthread_t threads[MAX_THREADS];
    thread_data_t data[MAX_THREADS];

    int size = MAX_SIZE;
    int chunk_size = size / num_threads;

    for (int i = 0; i < num_threads; i++) {
        data[i].id = i;
        data[i].start = i * chunk_size;
        data[i].end = (i == num_threads - 1)? size : (i + 1) * chunk_size;

        pthread_create(&threads[i], NULL, thread_func, &data[i]);
    }

    int total_sum = 0;

    for (int i = 0; i < num_threads; i++) {
        void *result;
        pthread_join(threads[i], &result);
        total_sum += *(int*)result;
    }

    printf("Total sum: %d\n", total_sum);

    return 0;
}