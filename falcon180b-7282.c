//Falcon-180B DATASET v1.0 Category: Audio processing ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define SAMPLE_RATE 44100
#define FRAME_SIZE 1024
#define NUM_CHANNELS 2

typedef struct {
    int16_t *data;
    int num_samples;
} audio_buffer_t;

audio_buffer_t *create_buffer(int num_samples) {
    audio_buffer_t *buffer = (audio_buffer_t *)malloc(sizeof(audio_buffer_t));
    buffer->data = (int16_t *)malloc(num_samples * sizeof(int16_t));
    buffer->num_samples = num_samples;
    return buffer;
}

void destroy_buffer(audio_buffer_t *buffer) {
    free(buffer->data);
    free(buffer);
}

void fill_buffer(audio_buffer_t *buffer, int16_t value) {
    int i;
    for (i = 0; i < buffer->num_samples; i++) {
        buffer->data[i] = value;
    }
}

void add_buffers(audio_buffer_t *buffer1, audio_buffer_t *buffer2) {
    int i;
    for (i = 0; i < buffer1->num_samples; i++) {
        buffer1->data[i] += buffer2->data[i];
    }
}

void multiply_buffer(audio_buffer_t *buffer, int16_t factor) {
    int i;
    for (i = 0; i < buffer->num_samples; i++) {
        buffer->data[i] *= factor;
    }
}

void print_buffer(audio_buffer_t *buffer) {
    int i;
    for (i = 0; i < buffer->num_samples; i++) {
        printf("%d ", buffer->data[i]);
    }
    printf("\n");
}

int main() {
    int i;
    audio_buffer_t *buffer1 = create_buffer(FRAME_SIZE);
    audio_buffer_t *buffer2 = create_buffer(FRAME_SIZE);
    audio_buffer_t *buffer3 = create_buffer(FRAME_SIZE);

    fill_buffer(buffer1, 100);
    fill_buffer(buffer2, 200);

    add_buffers(buffer1, buffer2);
    print_buffer(buffer1);

    multiply_buffer(buffer1, 2);
    print_buffer(buffer1);

    destroy_buffer(buffer1);
    destroy_buffer(buffer2);
    destroy_buffer(buffer3);

    return 0;
}