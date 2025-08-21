//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define NUM_THREADS 4
#define NUM_ITERATIONS 1000000
#define NUM_ELEMENTS 1000000

typedef struct {
    int thread_id;
    int start_index;
    int end_index;
} ThreadData;

void *thread_function(void *arg) {
    ThreadData *data = (ThreadData *) arg;
    int thread_id = data->thread_id;
    int start_index = data->start_index;
    int end_index = data->end_index;

    int sum = 0;
    for (int i = start_index; i < end_index; i++) {
        sum += i;
    }

    printf("Thread %d computed sum: %d\n", thread_id, sum);

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    ThreadData data[NUM_THREADS];

    srand(time(NULL));

    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].thread_id = i;
        data[i].start_index = i * NUM_ELEMENTS / NUM_THREADS;
        data[i].end_index = (i == NUM_THREADS - 1)? NUM_ELEMENTS - 1 : (i + 1) * NUM_ELEMENTS / NUM_THREADS - 1;
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_function, &data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}