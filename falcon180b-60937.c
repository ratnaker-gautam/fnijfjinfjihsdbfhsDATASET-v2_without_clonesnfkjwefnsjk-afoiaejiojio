//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define BUFFER_SIZE 1000
#define NUM_THREADS 4

typedef struct {
    int id;
    int start_index;
    int end_index;
} thread_data_t;

void *process_data(void *arg) {
    int id = ((thread_data_t *) arg)->id;
    int start_index = ((thread_data_t *) arg)->start_index;
    int end_index = ((thread_data_t *) arg)->end_index;

    float input_buffer[BUFFER_SIZE];
    float output_buffer[BUFFER_SIZE];

    // Fill input buffer with random data
    for (int i = 0; i < BUFFER_SIZE; i++) {
        input_buffer[i] = rand() % 100;
    }

    // Perform some simple DSP operation on each thread's portion of the buffer
    for (int i = start_index; i < end_index; i++) {
        output_buffer[i] = input_buffer[i] * 2;
    }

    // Print results for debugging purposes
    printf("Thread %d processed data from index %d to %d\n", id, start_index, end_index);
    for (int i = start_index; i < end_index; i++) {
        printf("%f ", output_buffer[i]);
    }
    printf("\n");

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t thread_data[NUM_THREADS];

    // Initialize thread data
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].id = i;
        thread_data[i].start_index = i * (BUFFER_SIZE / NUM_THREADS);
        thread_data[i].end_index = (i + 1) * (BUFFER_SIZE / NUM_THREADS) - 1;
    }

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, process_data, &thread_data[i]);
    }

    // Join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}