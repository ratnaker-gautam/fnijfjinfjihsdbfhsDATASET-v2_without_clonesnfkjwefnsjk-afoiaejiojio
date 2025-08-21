//Falcon-180B DATASET v1.0 Category: Audio processing ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <limits.h>

#define BUFFER_SIZE 1024
#define SAMPLE_RATE 44100
#define PI 3.14159265358979323846

typedef struct {
    int16_t *buffer;
    int buffer_index;
} circular_buffer;

circular_buffer *create_circular_buffer(int size) {
    circular_buffer *cb = (circular_buffer *)malloc(sizeof(circular_buffer));
    if (cb == NULL) {
        perror("Error creating circular buffer");
        exit(EXIT_FAILURE);
    }
    cb->buffer = (int16_t *)malloc(size * sizeof(int16_t));
    if (cb->buffer == NULL) {
        perror("Error creating buffer");
        exit(EXIT_FAILURE);
    }
    cb->buffer_index = 0;
    return cb;
}

void destroy_circular_buffer(circular_buffer *cb) {
    free(cb->buffer);
    free(cb);
}

void push_sample(circular_buffer *cb, int16_t sample) {
    cb->buffer[cb->buffer_index] = sample;
    cb->buffer_index = (cb->buffer_index + 1) % BUFFER_SIZE;
}

int16_t pop_sample(circular_buffer *cb) {
    int16_t sample = cb->buffer[cb->buffer_index];
    cb->buffer_index = (cb->buffer_index - 1 + BUFFER_SIZE) % BUFFER_SIZE;
    return sample;
}

int main() {
    circular_buffer *input_buffer = create_circular_buffer(BUFFER_SIZE);
    circular_buffer *output_buffer = create_circular_buffer(BUFFER_SIZE);
    int16_t sample;
    int i;

    for (i = 0; i < SAMPLE_RATE; i++) {
        sample = sin(2 * PI * 440 * i / SAMPLE_RATE) * 32767;
        push_sample(input_buffer, sample);
    }

    for (i = 0; i < SAMPLE_RATE; i++) {
        sample = pop_sample(input_buffer);
        push_sample(output_buffer, sample * 2);
    }

    for (i = 0; i < SAMPLE_RATE; i++) {
        sample = pop_sample(output_buffer);
        printf("%d ", sample);
    }

    destroy_circular_buffer(input_buffer);
    destroy_circular_buffer(output_buffer);

    return 0;
}