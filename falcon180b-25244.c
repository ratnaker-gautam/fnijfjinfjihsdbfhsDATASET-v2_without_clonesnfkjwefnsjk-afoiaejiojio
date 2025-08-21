//Falcon-180B DATASET v1.0 Category: Audio processing ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <pthread.h>

#define SAMPLE_RATE 44100
#define BUFFER_SIZE 1024
#define NUM_THREADS 4

typedef struct {
    int id;
    int start_sample;
    int end_sample;
} thread_data;

void *process_thread(void *arg) {
    thread_data *data = arg;
    int id = data->id;
    int start_sample = data->start_sample;
    int end_sample = data->end_sample;

    float *input_buffer = malloc(BUFFER_SIZE * sizeof(float));
    float *output_buffer = malloc(BUFFER_SIZE * sizeof(float));

    for (int i = start_sample; i < end_sample; i++) {
        input_buffer[i % BUFFER_SIZE] = sin(2 * M_PI * 440 * (i / SAMPLE_RATE));
    }

    for (int i = 0; i < BUFFER_SIZE; i++) {
        output_buffer[i] = input_buffer[i] * 0.5;
    }

    printf("Thread %d processed samples %d to %d\n", id, start_sample, end_sample);

    free(input_buffer);
    free(output_buffer);

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data data[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].id = i + 1;
        data[i].start_sample = i * BUFFER_SIZE;
        data[i].end_sample = (i + 1) * BUFFER_SIZE - 1;

        pthread_create(&threads[i], NULL, process_thread, &data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}