//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000000
#define NUM_THREADS 4

int shared_array[SIZE];

void fill_array(int start, int end) {
    for (int i = start; i <= end; i++) {
        shared_array[i] = i;
    }
}

void sum_array(int start, int end) {
    int sum = 0;
    for (int i = start; i <= end; i++) {
        sum += shared_array[i];
    }
    printf("Sum of elements in range [%d, %d] is %d\n", start, end, sum);
}

void *thread_func(void *arg) {
    int thread_num = *(int *) arg;
    int start = thread_num * SIZE / NUM_THREADS;
    int end = (thread_num + 1) * SIZE / NUM_THREADS;

    fill_array(start, end);
    sum_array(start, end);

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int ids[NUM_THREADS];

    srand(time(NULL));

    for (int i = 0; i < NUM_THREADS; i++) {
        ids[i] = i;
        pthread_create(&threads[i], NULL, thread_func, &ids[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}