//Falcon-180B DATASET v1.0 Category: Audio processing ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <math.h>

#define NUM_THREADS 4
#define SAMPLE_RATE 44100
#define BUFFER_SIZE 1024

typedef struct {
    int id;
    double *buffer;
    pthread_mutex_t mutex;
} thread_data_t;

void *process_audio(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    int id = data->id;
    double *buffer = data->buffer;

    for (int i = 0; i < BUFFER_SIZE; i++) {
        pthread_mutex_lock(&data->mutex);
        double sample = buffer[i];
        sample *= 2.0;
        buffer[i] = sample;
        pthread_mutex_unlock(&data->mutex);
    }

    printf("Thread %d finished processing buffer\n", id);
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t data[NUM_THREADS];

    double *buffer = (double *) malloc(SAMPLE_RATE * BUFFER_SIZE * sizeof(double));

    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].id = i;
        data[i].buffer = buffer;
        pthread_mutex_init(&data[i].mutex, NULL);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, process_audio, &data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    free(buffer);
    return 0;
}