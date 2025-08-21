//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_THREADS 5

struct thread_data {
    int thread_id;
    int sum;
};

void *thread_function(void *data) {
    struct thread_data *thread_data = (struct thread_data *)data;

    // Perform some computation
    for (int i = 0; i < 1000000; i++) {
        thread_data->sum += i;
    }

    // Print the thread ID and the sum
    printf("Thread %d: %d\n", thread_data->thread_id, thread_data->sum);

    return NULL;
}

int main() {
    // Create the thread data
    struct thread_data thread_data[NUM_THREADS];

    // Create the threads
    pthread_t threads[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i;
        thread_data[i].sum = 0;
        pthread_create(&threads[i], NULL, thread_function, &thread_data[i]);
    }

    // Join the threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the total sum
    int total_sum = 0;
    for (int i = 0; i < NUM_THREADS; i++) {
        total_sum += thread_data[i].sum;
    }
    printf("Total sum: %d\n", total_sum);

    return 0;
}