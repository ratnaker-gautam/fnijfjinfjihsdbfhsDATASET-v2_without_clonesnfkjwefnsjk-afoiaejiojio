//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_SIZE 1000000
#define MAX_THREADS 8

typedef struct {
    int index;
    int size;
} ThreadData;

void *thread_func(void *param) {
    ThreadData *data = (ThreadData *) param;
    int start_index = data->index * data->size / MAX_THREADS;
    int end_index = (data->index + 1) * data->size / MAX_THREADS - 1;
    int sum = 0;

    for (int i = start_index; i <= end_index; i++) {
        sum += i;
    }

    return (void *) sum;
}

int main(int argc, char *argv[]) {
    int num_threads = atoi(argv[1]);
    int size = MAX_SIZE / num_threads;

    pthread_t threads[MAX_THREADS];
    ThreadData data[MAX_THREADS];

    srand(time(NULL));

    for (int i = 0; i < num_threads; i++) {
        data[i].index = i;
        data[i].size = size;
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, thread_func, &data[i]);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}