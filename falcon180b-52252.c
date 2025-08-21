//Falcon-180B DATASET v1.0 Category: Audio processing ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define BUFFER_SIZE 1024
#define NUM_SAMPLES 1000

typedef struct {
    int freq;
    int amp;
    int phase;
} tone_t;

void generate_tone(tone_t *tone, int16_t *buffer, int num_samples) {
    double phase_inc = 2.0 * M_PI * tone->freq / SAMPLE_RATE;
    for (int i = 0; i < num_samples; i++) {
        double phase = tone->phase;
        buffer[i] = (int16_t) (tone->amp * sin(phase));
        tone->phase += phase_inc;
        if (tone->phase >= 2.0 * M_PI) {
            tone->phase -= 2.0 * M_PI;
        }
    }
}

int main() {
    int16_t buffer[BUFFER_SIZE];
    tone_t tone = {440, 100, 0};

    FILE *input_file = fopen("input.raw", "rb");
    if (input_file == NULL) {
        printf("Error opening input file\n");
        return 1;
    }

    FILE *output_file = fopen("output.raw", "wb");
    if (output_file == NULL) {
        printf("Error opening output file\n");
        return 1;
    }

    for (int i = 0; i < NUM_SAMPLES; i++) {
        int16_t sample = 0;
        fread(&sample, 2, 1, input_file);
        buffer[i] = sample;
    }

    generate_tone(&tone, buffer, NUM_SAMPLES);

    for (int i = 0; i < NUM_SAMPLES; i++) {
        fwrite(&buffer[i], 2, 1, output_file);
    }

    fclose(input_file);
    fclose(output_file);

    return 0;
}