//Falcon-180B DATASET v1.0 Category: Audio processing ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define SAMPLE_RATE 44100
#define BUFFER_SIZE 1024
#define NUM_CHANNELS 2

typedef struct {
    int16_t *buffer;
    int buffer_size;
    int position;
} audio_buffer;

void init_buffer(audio_buffer *buffer, int size) {
    buffer->buffer = (int16_t *)malloc(size * sizeof(int16_t));
    buffer->buffer_size = size;
    buffer->position = 0;
}

void free_buffer(audio_buffer *buffer) {
    free(buffer->buffer);
}

void write_sample(audio_buffer *buffer, int16_t sample) {
    if (buffer->position >= buffer->buffer_size) {
        buffer->position = 0;
    }
    buffer->buffer[buffer->position++] = sample;
}

int16_t read_sample(audio_buffer *buffer) {
    if (buffer->position >= buffer->buffer_size) {
        return 0;
    }
    return buffer->buffer[buffer->position++];
}

int main() {
    audio_buffer input_buffer;
    audio_buffer output_buffer;
    int16_t sample;
    int i;

    init_buffer(&input_buffer, BUFFER_SIZE);
    init_buffer(&output_buffer, BUFFER_SIZE);

    for (i = 0; i < SAMPLE_RATE * 5; i++) {
        sample = (int16_t)(sin(i * 440 * 2 * M_PI / SAMPLE_RATE) * 32767);
        write_sample(&input_buffer, sample);
    }

    for (i = 0; i < SAMPLE_RATE * 5; i++) {
        sample = read_sample(&input_buffer);
        write_sample(&output_buffer, sample);
    }

    for (i = 0; i < SAMPLE_RATE * 5; i++) {
        sample = read_sample(&output_buffer);
        printf("%d\n", sample);
    }

    free_buffer(&input_buffer);
    free_buffer(&output_buffer);

    return 0;
}