//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM_THREADS 10

// Data structure to hold thread information
typedef struct {
    pthread_t thread_id;
    int thread_num;
} thread_data_t;

// Function to be executed by each thread
void *thread_function(void *arg) {
    int thread_num = *(int*) arg;
    int count = 0;

    // Simulate some work
    for (int i = 0; i < 1000000; i++) {
        count++;
    }

    // Print thread number and count
    printf("Thread %d completed %d iterations\n", thread_num, count);

    return NULL;
}

// Main function
int main(int argc, char *argv[]) {
    int num_threads = 5;
    pthread_t threads[MAX_NUM_THREADS];
    thread_data_t thread_data[MAX_NUM_THREADS];

    // Initialize random seed
    srand(time(NULL));

    // Create threads
    for (int i = 0; i < num_threads; i++) {
        thread_data[i].thread_num = i + 1; // Thread numbers start at 1
        pthread_create(&threads[i], NULL, thread_function, &thread_data[i]);
    }

    // Join threads
    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}