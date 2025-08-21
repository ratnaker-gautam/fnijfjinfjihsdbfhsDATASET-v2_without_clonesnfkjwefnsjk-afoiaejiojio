//GEMINI-pro DATASET v1.0 Category: System boot optimizer ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <pthread.h>

#define NUM_THREADS 4

typedef struct {
    int id;
    int start;
    int end;
    int result;
} thread_args;

// Thread function
void *thread_func(void *arg) {
    thread_args *args = (thread_args *)arg;

    // Calculate the sum of numbers in the given range
    int sum = 0;
    for (int i = args->start; i <= args->end; i++) {
        sum += i;
    }

    // Store the result in the thread args
    args->result = sum;

    return NULL;
}

int main() {
    struct timeval start, end;
    gettimeofday(&start, NULL);

    // Create thread arguments for each thread
    thread_args args[NUM_THREADS];
    int range_size = 1000000 / NUM_THREADS;
    for (int i = 0; i < NUM_THREADS; i++) {
        args[i].id = i;
        args[i].start = i * range_size + 1;
        args[i].end = (i + 1) * range_size;
    }

    // Create threads
    pthread_t threads[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, &args[i]);
    }

    // Join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Calculate the total sum
    int total_sum = 0;
    for (int i = 0; i < NUM_THREADS; i++) {
        total_sum += args[i].result;
    }

    printf("Total sum: %d\n", total_sum);

    gettimeofday(&end, NULL);
    double time_taken = (end.tv_sec - start.tv_sec) * 1000000 + (end.tv_usec - start.tv_usec);
    printf("Time taken: %f microseconds\n", time_taken);

    return 0;
}