//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000
#define MAX_THREADS 4
#define MAX_ITERATIONS 1000000

int shared_data[MAX_SIZE];
int thread_results[MAX_THREADS];

void fill_array(int start, int end) {
    int i;
    for (i = start; i <= end; i++) {
        shared_data[i] = i;
    }
}

void sum_array(int start, int end, int thread_id) {
    int sum = 0;
    int i;
    for (i = start; i <= end; i++) {
        sum += shared_data[i];
    }
    thread_results[thread_id] = sum;
}

int main() {
    int i, j;
    pthread_t threads[MAX_THREADS];
    int thread_stack[MAX_THREADS][1024];
    int num_threads;
    int chunk_size;
    int iterations;
    struct timespec start, end;

    srand(time(NULL));
    for (i = 0; i < MAX_SIZE; i++) {
        shared_data[i] = rand() % 100;
    }

    printf("Enter number of threads: ");
    scanf("%d", &num_threads);

    if (num_threads > MAX_THREADS || num_threads <= 0) {
        printf("Invalid number of threads.\n");
        exit(1);
    }

    iterations = MAX_ITERATIONS / num_threads;
    chunk_size = MAX_SIZE / num_threads;

    for (i = 0; i < num_threads; i++) {
        thread_results[i] = 0;
        pthread_create(&threads[i], NULL, (void *) sum_array, (void *) &i);
    }

    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Results:\n");
    for (i = 0; i < num_threads; i++) {
        printf("Thread %d: %d\n", i, thread_results[i]);
    }

    return 0;
}