//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000000
#define MAX_THREADS 16

long long int shared_array[SIZE];

void init_array(void) {
    int i;
    for (i = 0; i < SIZE; i++) {
        shared_array[i] = i;
    }
}

void sum_array(int start, int end) {
    int i;
    long long int sum = 0;
    for (i = start; i <= end; i++) {
        sum += shared_array[i];
    }
    printf("Sum of elements from %d to %d: %lld\n", start, end, sum);
}

void *thread_func(void *arg) {
    int thread_id = *(int *) arg;
    int start = thread_id * SIZE / MAX_THREADS;
    int end = (thread_id + 1) * SIZE / MAX_THREADS;
    sum_array(start, end);
    return NULL;
}

int main() {
    int i;
    pthread_t threads[MAX_THREADS];
    int thread_ids[MAX_THREADS];

    init_array();

    for (i = 0; i < MAX_THREADS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, thread_func, &thread_ids[i]);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}