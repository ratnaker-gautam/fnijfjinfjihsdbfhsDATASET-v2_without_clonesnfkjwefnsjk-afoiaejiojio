//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/time.h>

#define NUM_THREADS 4
#define MAX_NUM 10000000  // Up to which number we calculate the sum of squares

typedef struct {
    int start;
    int end;
    long long result;
} ThreadData;

void* calculate_sum_of_squares(void* args) {
    ThreadData* data = (ThreadData*)args;
    long long sum = 0;
    for (int i = data->start; i <= data->end; i++) {
        sum += (long long)i * i;
    }
    data->result = sum;
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];
    
    struct timeval start, end;
    gettimeofday(&start, NULL);

    int range = MAX_NUM / NUM_THREADS;

    // Creating threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].start = i * range + 1;
        thread_data[i].end = (i == NUM_THREADS - 1) ? MAX_NUM : (i + 1) * range;
        thread_data[i].result = 0;

        if (pthread_create(&threads[i], NULL, calculate_sum_of_squares, (void*)&thread_data[i]) != 0) {
            perror("Failed to create thread");
            return 1;
        }
    }

    // Waiting for threads to finish
    long long total_sum = 0;
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
        total_sum += thread_data[i].result;
    }

    gettimeofday(&end, NULL);
    long seconds = end.tv_sec - start.tv_sec;
    long microseconds = end.tv_usec - start.tv_usec;
    long elapsed = seconds * 1000000 + microseconds;

    printf("Total sum of squares from 1 to %d is: %lld\n", MAX_NUM, total_sum);
    printf("Execution time: %ld microseconds\n", elapsed);

    return 0;
}