//Falcon-180B DATASET v1.0 Category: Audio processing ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define FRAME_SIZE 1024

typedef struct {
    float *data;
    int size;
} AudioBuffer;

void init_buffer(AudioBuffer *buffer, int size) {
    buffer->data = (float *)malloc(size * sizeof(float));
    buffer->size = size;
}

void destroy_buffer(AudioBuffer *buffer) {
    free(buffer->data);
}

void fill_buffer(AudioBuffer *buffer, float value) {
    int i;
    for (i = 0; i < buffer->size; i++) {
        buffer->data[i] = value;
    }
}

void process_buffer(AudioBuffer *input_buffer, AudioBuffer *output_buffer, int frame_size) {
    int i;
    for (i = 0; i < frame_size; i++) {
        output_buffer->data[i] = input_buffer->data[i] * 2;
    }
}

int main() {
    AudioBuffer input_buffer, output_buffer;
    init_buffer(&input_buffer, FRAME_SIZE);
    init_buffer(&output_buffer, FRAME_SIZE);

    float input_data[FRAME_SIZE];
    float output_data[FRAME_SIZE];

    int i;
    for (i = 0; i < FRAME_SIZE; i++) {
        input_data[i] = sin(2 * M_PI * i / SAMPLE_RATE);
    }

    fill_buffer(&input_buffer, input_data[0]);

    process_buffer(&input_buffer, &output_buffer, FRAME_SIZE);

    for (i = 0; i < FRAME_SIZE; i++) {
        printf("%f ", output_data[i]);
    }

    destroy_buffer(&input_buffer);
    destroy_buffer(&output_buffer);

    return 0;
}