//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_THREADS 4
#define MAX_SIZE 1000000

typedef struct {
    int start_index;
    int end_index;
} ThreadData;

void *thread_function(void *arg) {
    ThreadData *data = arg;
    int start_index = data->start_index;
    int end_index = data->end_index;
    int sum = 0;

    for (int i = start_index; i <= end_index; i++) {
        sum += i;
    }

    pthread_exit(0);
}

int main() {
    int num_threads = NUM_THREADS;
    pthread_t threads[NUM_THREADS];
    ThreadData data[NUM_THREADS];

    int size = MAX_SIZE / num_threads;
    int remainder = MAX_SIZE % num_threads;

    for (int i = 0; i < num_threads - 1; i++) {
        data[i].start_index = i * size;
        data[i].end_index = (i + 1) * size - 1;
    }

    data[num_threads - 1].start_index = (num_threads - 1) * size;
    data[num_threads - 1].end_index = MAX_SIZE - 1;

    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, thread_function, &data[i]);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}