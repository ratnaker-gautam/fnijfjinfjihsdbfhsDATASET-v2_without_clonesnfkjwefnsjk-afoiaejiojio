//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>

#define NUM_THREADS 4
#define BUFFER_SIZE 1024

typedef struct {
    int id;
    float *data;
    int start_index;
    int end_index;
} thread_data_t;

void *process_data(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    int i;
    for (i = data->start_index; i < data->end_index; i++) {
        data->data[i] = sin(data->data[i]);
    }
    return NULL;
}

int main() {
    float buffer[BUFFER_SIZE];
    pthread_t threads[NUM_THREADS];
    thread_data_t thread_data[NUM_THREADS];
    int i;

    // Initialize buffer with random values
    srand(time(NULL));
    for (i = 0; i < BUFFER_SIZE; i++) {
        buffer[i] = rand() % 100;
    }

    // Divide buffer into NUM_THREADS parts
    int chunk_size = BUFFER_SIZE / NUM_THREADS;
    for (i = 0; i < NUM_THREADS; i++) {
        thread_data[i].id = i + 1;
        thread_data[i].data = buffer;
        thread_data[i].start_index = i * chunk_size;
        thread_data[i].end_index = (i == NUM_THREADS - 1)? BUFFER_SIZE : (i + 1) * chunk_size;
    }

    // Create threads and process data
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, process_data, (void *)&thread_data[i]);
    }
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print processed buffer
    printf("Processed buffer:\n");
    for (i = 0; i < BUFFER_SIZE; i++) {
        printf("%f ", buffer[i]);
    }
    printf("\n");

    return 0;
}