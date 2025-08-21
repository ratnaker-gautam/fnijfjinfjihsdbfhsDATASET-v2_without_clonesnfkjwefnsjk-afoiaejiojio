//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NUM_THREADS 32
#define MAX_NUM_SAMPLES 1000000

typedef struct {
    int id;
    int start_index;
    int end_index;
} ThreadData;

void* thread_func(void* arg) {
    ThreadData* data = (ThreadData*) arg;
    int start_index = data->start_index;
    int end_index = data->end_index;
    int sum = 0;

    for (int i = start_index; i <= end_index; i++) {
        sum += i;
    }

    printf("Thread %d computed sum of %d numbers: %d\n", data->id, end_index - start_index + 1, sum);
    pthread_exit(0);
}

int main() {
    int num_threads = 4;
    int num_samples = MAX_NUM_SAMPLES / num_threads;
    int max_index = MAX_NUM_SAMPLES - 1;
    int sample_size = 0;
    int* samples = NULL;
    pthread_t threads[MAX_NUM_THREADS];
    ThreadData thread_data[MAX_NUM_THREADS];

    srand(time(NULL));

    // Generate random samples
    samples = (int*) malloc(MAX_NUM_SAMPLES * sizeof(int));
    if (samples == NULL) {
        printf("Error: Failed to allocate memory for samples.\n");
        exit(1);
    }

    for (int i = 0; i < MAX_NUM_SAMPLES; i++) {
        samples[i] = rand() % max_index;
    }

    // Split samples among threads
    for (int i = 0; i < num_threads; i++) {
        thread_data[i].id = i + 1;
        thread_data[i].start_index = i * num_samples;
        thread_data[i].end_index = (i == num_threads - 1)? max_index : (i + 1) * num_samples - 1;
    }

    // Create threads
    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void*) &thread_data[i]);
    }

    // Join threads
    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    free(samples);
    return 0;
}