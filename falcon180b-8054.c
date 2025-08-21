//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM_THREADS 10
#define NUM_ITERATIONS 1000000

typedef struct thread_data {
    int id;
    int iterations;
} thread_data_t;

void* thread_function(void* arg) {
    thread_data_t* thread_data = (thread_data_t*) arg;
    int i;

    for (i = 0; i < thread_data->iterations; i++) {
        int j = 0;
        while (j++ < 10000) {
            ;
        }
    }

    return NULL;
}

int main() {
    int num_threads;
    thread_data_t* thread_data;
    pthread_t threads[MAX_NUM_THREADS];
    int i;

    // Get number of threads from user
    printf("Enter number of threads: ");
    scanf("%d", &num_threads);

    if (num_threads > MAX_NUM_THREADS) {
        printf("Error: Too many threads!\n");
        return 1;
    }

    // Initialize thread data
    thread_data = (thread_data_t*) malloc(num_threads * sizeof(thread_data_t));

    for (i = 0; i < num_threads; i++) {
        thread_data[i].id = i + 1;
        thread_data[i].iterations = NUM_ITERATIONS / num_threads;
    }

    // Create threads
    for (i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, thread_function, (void*) &thread_data[i]);
    }

    // Join threads
    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    free(thread_data);

    return 0;
}