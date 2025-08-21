//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_THREADS 4
#define ARRAY_SIZE 10000000

int shared_array[ARRAY_SIZE];

void init_array(void) {
    int i;
    for (i = 0; i < ARRAY_SIZE; i++) {
        shared_array[i] = i;
    }
}

void *thread_func(void *arg) {
    int thread_id = (int) arg;
    int start_index = thread_id * ARRAY_SIZE / NUM_THREADS;
    int end_index = (thread_id + 1) * ARRAY_SIZE / NUM_THREADS;

    int sum = 0;
    for (int i = start_index; i < end_index; i++) {
        sum += shared_array[i];
    }

    printf("Thread %d computed sum: %d\n", thread_id, sum);

    return NULL;
}

int main() {
    srand(time(NULL));

    init_array();

    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, thread_func, (void *) &thread_ids[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}