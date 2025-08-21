//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000
#define MAX_THREADS 8

typedef struct {
    int id;
    int start;
    int end;
} thread_data;

void *runner(void *param) {
    thread_data *data = param;
    int id = data->id;
    int start = data->start;
    int end = data->end;

    for (int i = start; i <= end; i++) {
        printf("Thread %d processing element %d\n", id, i);
    }

    return NULL;
}

int main() {
    int size = MAX_SIZE;
    int num_threads = MAX_THREADS;
    pthread_t threads[MAX_THREADS];

    int chunk_size = size / num_threads;

    thread_data data[MAX_THREADS];

    for (int i = 0; i < num_threads; i++) {
        data[i].id = i + 1;
        data[i].start = i * chunk_size;
        data[i].end = (i == num_threads - 1)? size - 1 : (i + 1) * chunk_size - 1;

        printf("Thread %d will process elements %d to %d\n", i + 1, data[i].start, data[i].end);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, runner, &data[i]);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}