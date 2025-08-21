//Falcon-180B DATASET v1.0 Category: Audio processing ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define BUFFER_SIZE 1024

typedef struct {
    int16_t buffer[BUFFER_SIZE];
    int16_t read_ptr;
    int16_t write_ptr;
    int16_t count;
} circular_buffer;

circular_buffer *create_circular_buffer() {
    circular_buffer *buffer = malloc(sizeof(circular_buffer));
    buffer->read_ptr = 0;
    buffer->write_ptr = 0;
    buffer->count = 0;
    return buffer;
}

void destroy_circular_buffer(circular_buffer *buffer) {
    free(buffer);
}

void write_circular_buffer(circular_buffer *buffer, int16_t sample) {
    if (buffer->count == BUFFER_SIZE) {
        printf("Buffer is full\n");
        return;
    }
    buffer->buffer[buffer->write_ptr] = sample;
    buffer->write_ptr = (buffer->write_ptr + 1) % BUFFER_SIZE;
    buffer->count++;
}

int16_t read_circular_buffer(circular_buffer *buffer) {
    if (buffer->count == 0) {
        printf("Buffer is empty\n");
        return 0;
    }
    int16_t sample = buffer->buffer[buffer->read_ptr];
    buffer->read_ptr = (buffer->read_ptr + 1) % BUFFER_SIZE;
    buffer->count--;
    return sample;
}

void process_buffer(circular_buffer *buffer, int16_t (*process_function)(int16_t)) {
    for (int i = 0; i < buffer->count; i++) {
        int16_t sample = read_circular_buffer(buffer);
        int16_t processed_sample = process_function(sample);
        write_circular_buffer(buffer, processed_sample);
    }
}

int16_t add_one(int16_t sample) {
    return sample + 1;
}

int main() {
    circular_buffer *buffer = create_circular_buffer();

    for (int i = 0; i < SAMPLE_RATE / BUFFER_SIZE; i++) {
        int16_t sample = (int16_t)sin((double)i / SAMPLE_RATE * 2 * M_PI);
        write_circular_buffer(buffer, sample);
    }

    process_buffer(buffer, add_one);

    for (int i = 0; i < buffer->count; i++) {
        int16_t sample = read_circular_buffer(buffer);
        printf("%d\n", sample);
    }

    destroy_circular_buffer(buffer);
    return 0;
}