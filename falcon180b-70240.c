//Falcon-180B DATASET v1.0 Category: Audio processing ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define PI 3.14159265358979323846
#define SAMPLE_RATE 44100
#define BUFFER_SIZE 1024

typedef struct {
    float *input_buffer;
    float *output_buffer;
    int buffer_size;
    int sample_rate;
} AudioBuffer;

void init_buffer(AudioBuffer *buffer) {
    buffer->input_buffer = (float *)malloc(buffer->buffer_size * sizeof(float));
    buffer->output_buffer = (float *)malloc(buffer->buffer_size * sizeof(float));
    for (int i = 0; i < buffer->buffer_size; i++) {
        buffer->input_buffer[i] = 0.0;
        buffer->output_buffer[i] = 0.0;
    }
}

void free_buffer(AudioBuffer *buffer) {
    free(buffer->input_buffer);
    free(buffer->output_buffer);
}

void process_buffer(AudioBuffer *buffer) {
    for (int i = 0; i < buffer->buffer_size; i++) {
        buffer->output_buffer[i] = buffer->input_buffer[i] * 2.0;
    }
}

int main() {
    AudioBuffer buffer;
    buffer.buffer_size = BUFFER_SIZE;
    buffer.sample_rate = SAMPLE_RATE;

    init_buffer(&buffer);

    FILE *input_file = fopen("input.wav", "rb");
    if (input_file == NULL) {
        printf("Error opening input file\n");
        return 1;
    }

    FILE *output_file = fopen("output.wav", "wb");
    if (output_file == NULL) {
        printf("Error opening output file\n");
        return 1;
    }

    fwrite(&buffer.buffer_size, sizeof(int), 1, output_file);
    fwrite(&buffer.sample_rate, sizeof(int), 1, output_file);

    while (!feof(input_file)) {
        fread(buffer.input_buffer, sizeof(float), buffer.buffer_size, input_file);
        process_buffer(&buffer);
        fwrite(buffer.output_buffer, sizeof(float), buffer.buffer_size, output_file);
    }

    free_buffer(&buffer);
    fclose(input_file);
    fclose(output_file);

    return 0;
}