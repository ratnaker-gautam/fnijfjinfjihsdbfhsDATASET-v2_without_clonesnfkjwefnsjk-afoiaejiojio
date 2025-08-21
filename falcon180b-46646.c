//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM_THREADS 10
#define MAX_NUM_ELEMENTS 1000000

int arr[MAX_NUM_ELEMENTS];

void *sum_thread(void *arg) {
    int start = *(int *) arg;
    int end = start + MAX_NUM_ELEMENTS / MAX_NUM_THREADS;
    int sum = 0;

    for (int i = start; i < end; i++) {
        sum += arr[i];
    }

    pthread_exit((void *) &sum);
}

int main() {
    int num_threads = MAX_NUM_THREADS;
    pthread_t threads[MAX_NUM_THREADS];
    int thread_args[MAX_NUM_THREADS];

    srand(time(NULL));

    for (int i = 0; i < MAX_NUM_ELEMENTS; i++) {
        arr[i] = rand() % 100;
    }

    for (int i = 0; i < num_threads; i++) {
        int start = i * MAX_NUM_ELEMENTS / num_threads;
        int end = (i == num_threads - 1)? MAX_NUM_ELEMENTS : (i + 1) * MAX_NUM_ELEMENTS / num_threads;
        thread_args[i] = (void *) &start;
        pthread_create(&threads[i], NULL, sum_thread, &thread_args[i]);
    }

    int total_sum = 0;

    for (int i = 0; i < num_threads; i++) {
        void *retval;
        pthread_join(threads[i], &retval);
        int sum = *(int *) retval;
        total_sum += sum;
    }

    printf("Total sum: %d\n", total_sum);

    return 0;
}