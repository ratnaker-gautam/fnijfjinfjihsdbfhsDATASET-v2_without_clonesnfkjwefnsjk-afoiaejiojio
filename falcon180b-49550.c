//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <pthread.h>

#define NUM_SAMPLES 1024
#define NUM_THREADS 4

typedef struct {
    int thread_id;
    float *data;
    int start_index;
    int end_index;
} thread_data_t;

void *process_data(void *arg) {
    thread_data_t *thread_data = (thread_data_t *) arg;
    int thread_id = thread_data->thread_id;
    float *data = thread_data->data;
    int start_index = thread_data->start_index;
    int end_index = thread_data->end_index;

    for (int i = start_index; i < end_index; i++) {
        data[i] *= 2;
    }

    printf("Thread %d processed data from index %d to %d\n", thread_id, start_index, end_index);

    pthread_exit(0);
}

int main() {
    float data[NUM_SAMPLES];
    for (int i = 0; i < NUM_SAMPLES; i++) {
        data[i] = i;
    }

    pthread_t threads[NUM_THREADS];
    thread_data_t thread_data[NUM_THREADS];

    int chunk_size = NUM_SAMPLES / NUM_THREADS;
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i;
        thread_data[i].data = data;
        thread_data[i].start_index = i * chunk_size;
        thread_data[i].end_index = (i == NUM_THREADS - 1)? NUM_SAMPLES : (i + 1) * chunk_size;

        pthread_create(&threads[i], NULL, process_data, &thread_data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}