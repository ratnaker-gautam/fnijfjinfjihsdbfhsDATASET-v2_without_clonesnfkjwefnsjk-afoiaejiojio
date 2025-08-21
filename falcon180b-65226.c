//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000
#define NUM_THREADS 4

int shared_array[MAX_SIZE];
int thread_array[NUM_THREADS][MAX_SIZE];

void fill_array(int start, int end, int thread_id) {
    int i;
    for (i = start; i < end; i++) {
        shared_array[i] = thread_id;
    }
}

void sum_array(int start, int end, int thread_id) {
    int sum = 0;
    int i;
    for (i = start; i < end; i++) {
        sum += shared_array[i];
    }
    printf("Thread %d computed sum: %d\n", thread_id, sum);
}

int main() {
    int i, j;
    srand(time(NULL));

    // Fill the shared array with random values
    for (i = 0; i < MAX_SIZE; i++) {
        shared_array[i] = rand() % 10;
    }

    // Create threads
    pthread_t threads[NUM_THREADS];
    int thread_stack[NUM_THREADS][1024];
    for (i = 0; i < NUM_THREADS; i++) {
        int rc = pthread_create(&threads[i], NULL, sum_array, (void*)i);
        if (rc) {
            printf("Error: unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    // Wait for threads to finish
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}