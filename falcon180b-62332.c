//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_SIZE 1000000
#define NUM_THREADS 4

// Global data structure for thread communication
struct thread_data {
    int start;
    int end;
    float result;
};

void *thread_func(void *param) {
    struct thread_data *data = (struct thread_data *) param;
    int start = data->start;
    int end = data->end;
    float result = 0.0;

    // Calculate the sum of even numbers in the range
    for (int i = start; i <= end; i++) {
        if (i % 2 == 0) {
            result += i;
        }
    }

    // Store the result in the global data structure
    data->result = result;

    pthread_exit(NULL);
}

int main() {
    int num_threads = NUM_THREADS;
    pthread_t threads[NUM_THREADS];
    struct thread_data data[NUM_THREADS];

    // Initialize random seed
    srand(time(NULL));

    // Populate the global data structure
    for (int i = 0; i < num_threads; i++) {
        data[i].start = rand() % MAX_SIZE;
        data[i].end = data[i].start + MAX_SIZE / num_threads;
    }

    // Create threads
    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, thread_func, &data[i]);
    }

    // Join threads
    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the results
    printf("Results:\n");
    for (int i = 0; i < num_threads; i++) {
        printf("Thread %d: %f\n", i, data[i].result);
    }

    return 0;
}