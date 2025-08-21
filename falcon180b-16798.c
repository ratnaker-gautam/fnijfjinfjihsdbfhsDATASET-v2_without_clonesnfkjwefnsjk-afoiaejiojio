//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the structure for thread data
struct thread_data {
    int thread_id;
    int result;
};

// Function to be executed by each thread
void *thread_function(void *arg) {
    struct thread_data *data = (struct thread_data *) arg;
    int thread_id = data->thread_id;
    int result = 0;

    // Simulate some work being done by the thread
    for (int i = 0; i < 1000000; i++) {
        result += i;
    }

    // Store the result in the thread data structure
    data->result = result;

    printf("Thread %d finished with result %d\n", thread_id, result);

    return NULL;
}

int main() {
    int num_threads = 4;
    pthread_t threads[num_threads];
    struct thread_data data[num_threads];

    // Initialize thread data
    for (int i = 0; i < num_threads; i++) {
        data[i].thread_id = i + 1;
        data[i].result = 0;
    }

    // Create threads
    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, thread_function, &data[i]);
    }

    // Join threads
    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}