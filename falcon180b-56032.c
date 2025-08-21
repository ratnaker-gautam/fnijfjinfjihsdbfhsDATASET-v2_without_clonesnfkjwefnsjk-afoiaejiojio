//Falcon-180B DATASET v1.0 Category: Audio processing ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define FRAME_SIZE 1024
#define NUM_FRAMES 10

typedef struct {
    int index;
    int frame_size;
    float *buffer;
} AudioBuffer;

void *producer(void *arg) {
    AudioBuffer *buffer = (AudioBuffer *) arg;
    float sine_wave = 0;
    for (int i = 0; i < buffer->frame_size; i++) {
        sine_wave = sin(2 * M_PI * i / SAMPLE_RATE);
        buffer->buffer[i] = sine_wave;
    }
    return NULL;
}

void *consumer(void *arg) {
    AudioBuffer *buffer = (AudioBuffer *) arg;
    for (int i = 0; i < buffer->frame_size; i++) {
        printf("%f ", buffer->buffer[i]);
    }
    printf("\n");
    return NULL;
}

int main() {
    pthread_t producer_thread, consumer_thread;
    AudioBuffer buffer;
    buffer.index = 0;
    buffer.frame_size = FRAME_SIZE;
    buffer.buffer = (float *) malloc(buffer.frame_size * sizeof(float));

    pthread_create(&producer_thread, NULL, producer, &buffer);
    for (int i = 0; i < NUM_FRAMES; i++) {
        pthread_join(producer_thread, NULL);
        pthread_create(&consumer_thread, NULL, consumer, &buffer);
        pthread_join(consumer_thread, NULL);
    }

    free(buffer.buffer);
    return 0;
}