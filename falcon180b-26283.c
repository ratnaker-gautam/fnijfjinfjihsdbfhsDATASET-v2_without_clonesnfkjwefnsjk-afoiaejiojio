//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 10000
#define NUM_THREADS 4

int shared_array[MAX_SIZE];
int thread_results[NUM_THREADS];

void *thread_function(void *arg) {
    int start_index = *(int *) arg;
    int end_index = start_index + MAX_SIZE / NUM_THREADS;
    int sum = 0;

    for (int i = start_index; i < end_index; i++) {
        sum += shared_array[i];
    }

    thread_results[*(int *) arg] = sum;
    return NULL;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_SIZE; i++) {
        shared_array[i] = rand() % 10;
    }

    pthread_t threads[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        int start_index = i * MAX_SIZE / NUM_THREADS;
        int end_index = (i + 1) * MAX_SIZE / NUM_THREADS;

        pthread_create(&threads[i], NULL, thread_function, &i);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    int total_sum = 0;

    for (int i = 0; i < NUM_THREADS; i++) {
        total_sum += thread_results[i];
    }

    printf("Total sum: %d\n", total_sum);

    return 0;
}