//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define NUM_THREADS 4
#define ARRAY_SIZE 1000000
#define MAX 10000

int array[ARRAY_SIZE];
int min_values[NUM_THREADS];
int max_values[NUM_THREADS];

void* find_min_max(void* thread_id) {
    long tid = (long)thread_id;
    int start = (ARRAY_SIZE / NUM_THREADS) * tid;
    int end = (tid == NUM_THREADS - 1) ? ARRAY_SIZE : (ARRAY_SIZE / NUM_THREADS) * (tid + 1);
    
    int local_min = MAX;
    int local_max = -1;

    for (int i = start; i < end; i++) {
        if (array[i] < local_min) {
            local_min = array[i];
        }
        if (array[i] > local_max) {
            local_max = array[i];
        }
    }

    min_values[tid] = local_min;
    max_values[tid] = local_max;
    
    pthread_exit(NULL);
}

void populate_array() {
    srand(time(NULL));

    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % MAX; // Using a max limit for random values
    }
}

int main() {
    pthread_t threads[NUM_THREADS];
    clock_t start, end;

    populate_array();

    start = clock(); // Start timing

    for (long i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, find_min_max, (void*)i);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Combine results
    int overall_min = MAX;
    int overall_max = -1;
    for (int i = 0; i < NUM_THREADS; i++) {
        if (min_values[i] < overall_min) {
            overall_min = min_values[i];
        }
        if (max_values[i] > overall_max) {
            overall_max = max_values[i];
        }
    }

    end = clock(); // Stop timing
    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;

    printf("Overall Minimum: %d\n", overall_min);
    printf("Overall Maximum: %d\n", overall_max);
    printf("Time taken: %f seconds\n", time_taken);

    return 0;
}