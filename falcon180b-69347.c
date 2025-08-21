//Falcon-180B DATASET v1.0 Category: Audio processing ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define BUFFER_SIZE 1024

typedef struct {
    int id;
    int start_index;
    int end_index;
} thread_data_t;

void *process_audio(void *arg) {
    thread_data_t *data = arg;
    int start_index = data->start_index;
    int end_index = data->end_index;
    int i;
    float *buffer = malloc(sizeof(float) * BUFFER_SIZE);

    for (i = start_index; i < end_index; i++) {
        float sample = sin(i * 2 * M_PI / SAMPLE_RATE);
        buffer[i - start_index] = sample;
    }

    printf("Thread %d processed audio data from index %d to index %d\n", data->id, start_index, end_index);

    return buffer;
}

int main() {
    pthread_t threads[4];
    thread_data_t data[4];
    int i;

    for (i = 0; i < 4; i++) {
        data[i].id = i + 1;
        data[i].start_index = i * BUFFER_SIZE / 4;
        data[i].end_index = (i + 1) * BUFFER_SIZE / 4;
    }

    for (i = 0; i < 4; i++) {
        pthread_create(&threads[i], NULL, process_audio, &data[i]);
    }

    for (i = 0; i < 4; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}