//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100000000
#define MAX_THREADS 8

typedef struct {
    int start;
    int end;
} range_t;

typedef struct {
    int id;
    int *data;
} thread_data_t;

void *sum_range(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    int start = data->id * (MAX_SIZE / MAX_THREADS);
    int end = (data->id + 1) * (MAX_SIZE / MAX_THREADS);
    int sum = 0;
    for (int i = start; i < end; i++) {
        sum += data->data[i];
    }
    return (void *) sum;
}

int main() {
    int *data = (int *) malloc(MAX_SIZE * sizeof(int));
    for (int i = 0; i < MAX_SIZE; i++) {
        data[i] = i;
    }

    clock_t start_time = clock();
    range_t *ranges = (range_t *) malloc(MAX_THREADS * sizeof(range_t));
    thread_data_t *thread_data = (thread_data_t *) malloc(MAX_THREADS * sizeof(thread_data_t));
    for (int i = 0; i < MAX_THREADS; i++) {
        ranges[i].start = i * (MAX_SIZE / MAX_THREADS);
        ranges[i].end = (i + 1) * (MAX_SIZE / MAX_THREADS);
        thread_data[i].id = i;
        thread_data[i].data = data;
    }

    pthread_t threads[MAX_THREADS];
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, sum_range, (void *) &thread_data[i]);
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], (void **) &thread_data[i]);
    }

    clock_t end_time = clock();
    double elapsed_time = (double)(end_time - start_time) / CLOCKS_PER_SEC;

    printf("Elapsed time: %f seconds\n", elapsed_time);

    free(data);
    free(ranges);
    free(thread_data);
    return 0;
}