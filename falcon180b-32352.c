//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000
#define NUM_THREADS 4
#define NUM_ITERATIONS 100000

int shared_array[MAX_SIZE];
int thread_results[NUM_THREADS];
int num_threads;

void fill_array(int start, int end) {
    for (int i = start; i < end; i++) {
        shared_array[i] = i;
    }
}

void *thread_function(void *arg) {
    int thread_id = *(int *) arg;
    int start = thread_id * MAX_SIZE / num_threads;
    int end = (thread_id + 1) * MAX_SIZE / num_threads;

    for (int i = start; i < end; i++) {
        shared_array[i] *= 2;
    }

    return NULL;
}

int main() {
    srand(time(NULL));

    num_threads = NUM_THREADS;

    pthread_t threads[NUM_THREADS];

    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, thread_function, (void *) &i);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    for (int i = 0; i < MAX_SIZE; i++) {
        if (shared_array[i]!= 2 * i) {
            printf("Error: Invalid result at index %d\n", i);
            return 1;
        }
    }

    printf("All tests passed\n");
    return 0;
}