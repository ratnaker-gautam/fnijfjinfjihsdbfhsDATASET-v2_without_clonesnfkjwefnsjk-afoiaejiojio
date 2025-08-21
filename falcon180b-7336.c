//Falcon-180B DATASET v1.0 Category: Audio processing ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define PI 3.14159265358979323846

typedef struct {
    float *data;
    int length;
} AudioBuffer;

void generate_sine_wave(float frequency, float amplitude, AudioBuffer *buffer) {
    int i;
    float phase = 0.0;

    for (i = 0; i < buffer->length; i++) {
        float sample = amplitude * sin(2 * PI * frequency * phase);
        buffer->data[i] = sample;
        phase += 2 * PI * frequency / SAMPLE_RATE;
    }
}

void apply_reverb(AudioBuffer *input_buffer, AudioBuffer *output_buffer, float room_size) {
    int i, j;
    float decay_time = 0.05 * room_size;

    for (i = 0; i < input_buffer->length; i++) {
        float dry_signal = input_buffer->data[i];
        float wet_signal = 0.0;

        for (j = 0; j < input_buffer->length; j++) {
            float delay_time = (float)j / SAMPLE_RATE * decay_time;
            int delay_samples = (int)delay_time;
            float fractional_delay = delay_time - delay_samples;

            int read_index = (i - j + input_buffer->length) % input_buffer->length;
            float delayed_signal = input_buffer->data[read_index] * (1.0 - fractional_delay);

            wet_signal += delayed_signal;
        }

        output_buffer->data[i] = dry_signal + wet_signal * 0.5;
    }
}

int main() {
    AudioBuffer input_buffer, output_buffer;

    input_buffer.data = malloc(SAMPLE_RATE * sizeof(float));
    input_buffer.length = SAMPLE_RATE;

    output_buffer.data = malloc(SAMPLE_RATE * sizeof(float));
    output_buffer.length = SAMPLE_RATE;

    generate_sine_wave(440, 0.5, &input_buffer);

    apply_reverb(&input_buffer, &output_buffer, 1.0);

    free(input_buffer.data);
    free(output_buffer.data);

    return 0;
}