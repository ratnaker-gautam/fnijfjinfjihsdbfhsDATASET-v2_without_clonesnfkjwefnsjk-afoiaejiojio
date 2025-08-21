//Falcon-180B DATASET v1.0 Category: Audio processing ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SAMPLES 44100
#define MAX_CHANNELS 2

typedef struct {
    int16_t *data;
    int frames;
} AudioBuffer;

void init_buffer(AudioBuffer *buffer, int frames) {
    buffer->data = malloc(sizeof(int16_t) * frames * MAX_CHANNELS);
    memset(buffer->data, 0, sizeof(int16_t) * frames * MAX_CHANNELS);
    buffer->frames = frames;
}

void destroy_buffer(AudioBuffer *buffer) {
    free(buffer->data);
}

void process_audio(int16_t *input, int16_t *output, int frames) {
    for (int i = 0; i < frames * MAX_CHANNELS; i++) {
        output[i] = input[i] * 2;
    }
}

int main() {
    AudioBuffer input_buffer, output_buffer;

    init_buffer(&input_buffer, MAX_SAMPLES);
    init_buffer(&output_buffer, MAX_SAMPLES);

    int16_t *input_data = input_buffer.data;
    int16_t *output_data = output_buffer.data;

    for (int i = 0; i < MAX_SAMPLES; i++) {
        for (int j = 0; j < MAX_CHANNELS; j++) {
            input_data[i * MAX_CHANNELS + j] = (int16_t)rand() % 32768 - 16384;
        }
    }

    process_audio(input_data, output_data, MAX_SAMPLES);

    for (int i = 0; i < MAX_SAMPLES; i++) {
        for (int j = 0; j < MAX_CHANNELS; j++) {
            printf("%d ", output_data[i * MAX_CHANNELS + j]);
        }
        printf("\n");
    }

    destroy_buffer(&input_buffer);
    destroy_buffer(&output_buffer);

    return 0;
}