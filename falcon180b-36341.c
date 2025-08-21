//Falcon-180B DATASET v1.0 Category: Audio processing ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define FRAME_SIZE 1024
#define NUM_FRAMES 10

typedef struct {
    float *data;
    int size;
} AudioBuffer;

void init_buffer(AudioBuffer *buffer, int size) {
    buffer->data = (float *) malloc(size * sizeof(float));
    buffer->size = size;
}

void free_buffer(AudioBuffer *buffer) {
    free(buffer->data);
}

void generate_sine_wave(float *buffer, int size, float frequency, float amplitude) {
    for (int i = 0; i < size; i++) {
        float t = (float) i / SAMPLE_RATE;
        buffer[i] = amplitude * sin(2 * M_PI * frequency * t);
    }
}

void apply_reverb(AudioBuffer *input, AudioBuffer *output, float room_size, float damping) {
    int frame_size = input->size / NUM_FRAMES;
    int num_frames = output->size / frame_size;

    for (int i = 0; i < num_frames; i++) {
        for (int j = 0; j < frame_size; j++) {
            float t = (float) j / SAMPLE_RATE;
            float reverb_time = room_size * t * damping;
            float early_reflection = 0;
            float late_reflection = 0;

            for (int k = 0; k < i; k++) {
                int index = (i - k - 1) * frame_size + j;
                early_reflection += input->data[index] * exp(-reverb_time * (float) k / SAMPLE_RATE);
            }

            for (int k = i; k < num_frames - 1; k++) {
                int index = k * frame_size + j;
                late_reflection += output->data[index] * exp(-reverb_time * (float) (k - i - 1) / SAMPLE_RATE);
            }

            output->data[i * frame_size + j] = input->data[i * frame_size + j] + (early_reflection + late_reflection) / 2;
        }
    }
}

int main() {
    AudioBuffer input;
    init_buffer(&input, FRAME_SIZE * NUM_FRAMES);

    AudioBuffer output;
    init_buffer(&output, FRAME_SIZE * NUM_FRAMES);

    generate_sine_wave(input.data, input.size, 440, 0.5);

    apply_reverb(&input, &output, 0.5, 0.7);

    for (int i = 0; i < output.size; i++) {
        printf("%f\n", output.data[i]);
    }

    free_buffer(&input);
    free_buffer(&output);

    return 0;
}