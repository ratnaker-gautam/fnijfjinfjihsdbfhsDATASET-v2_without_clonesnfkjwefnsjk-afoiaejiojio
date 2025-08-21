//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: invasive
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<string.h>
#include<math.h>
#include<stdbool.h>

#define MAX_SIZE 1000000
#define MAX_THREADS 8

int data[MAX_SIZE];

void init(int size) {
    for(int i = 0; i < size; i++) {
        data[i] = i;
    }
}

void *thread_func(void *arg) {
    int thread_id = *(int *)arg;
    int start_index = thread_id * (MAX_SIZE / MAX_THREADS);
    int end_index = (thread_id + 1) * (MAX_SIZE / MAX_THREADS) - 1;

    for(int i = start_index; i <= end_index; i++) {
        data[i] *= 2;
    }

    return NULL;
}

int main() {
    int num_threads = MAX_THREADS;
    pthread_t threads[MAX_THREADS];

    init(MAX_SIZE);

    struct timespec start_time, end_time;

    if(clock_gettime(CLOCK_MONOTONIC, &start_time)!= 0) {
        printf("Error getting start time\n");
        exit(1);
    }

    for(int i = 0; i < num_threads; i++) {
        int thread_id = i;
        if(pthread_create(&threads[i], NULL, thread_func, &thread_id)!= 0) {
            printf("Error creating thread %d\n", i);
            exit(1);
        }
    }

    for(int i = 0; i < num_threads; i++) {
        if(pthread_join(threads[i], NULL)!= 0) {
            printf("Error joining thread %d\n", i);
            exit(1);
        }
    }

    if(clock_gettime(CLOCK_MONOTONIC, &end_time)!= 0) {
        printf("Error getting end time\n");
        exit(1);
    }

    double elapsed_time = (end_time.tv_sec - start_time.tv_sec) + (end_time.tv_nsec - start_time.tv_nsec) / 1000000000.0;

    printf("Elapsed time: %.6f seconds\n", elapsed_time);

    return 0;
}