//Falcon-180B DATASET v1.0 Category: Audio processing ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define FRAME_SIZE 1024
#define NUM_BANDS 32

typedef struct {
    float freq;
    float gain;
} Band;

void init_bands(Band* bands) {
    int i;
    for (i = 0; i < NUM_BANDS; i++) {
        bands[i].freq = (float)i / (NUM_BANDS - 1) * SAMPLE_RATE / 2;
        bands[i].gain = 0;
    }
}

void apply_eq(float* buffer, int num_samples, Band* bands) {
    int i, j;
    float gain = 0;
    for (i = 0; i < NUM_BANDS; i++) {
        for (j = 0; j < num_samples; j++) {
            float freq = 2 * M_PI * bands[i].freq / SAMPLE_RATE;
            float b = cos(freq);
            float a = -2 * b * cos(freq) + 1;
            float y = a * buffer[j] - b * buffer[j - 1] - a * buffer[j + 1];
            buffer[j] += y * bands[i].gain;
            gain += y * y;
        }
    }
}

int main() {
    Band bands[NUM_BANDS];
    init_bands(bands);

    FILE* input_file = fopen("input.wav", "rb");
    if (input_file == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }

    int num_samples;
    fseek(input_file, 0x2C, SEEK_SET);
    fread(&num_samples, sizeof(int), 1, input_file);

    float* buffer = malloc(FRAME_SIZE * sizeof(float));
    if (buffer == NULL) {
        printf("Error: could not allocate memory for buffer.\n");
        return 1;
    }

    int num_frames = num_samples / FRAME_SIZE;
    int i;
    for (i = 0; i < num_frames; i++) {
        fseek(input_file, 0x2C + i * (FRAME_SIZE / 4), SEEK_SET);
        fread(buffer, FRAME_SIZE * sizeof(float), 1, input_file);
        apply_eq(buffer, FRAME_SIZE, bands);
        fwrite(buffer, FRAME_SIZE * sizeof(float), 1, input_file);
    }

    fclose(input_file);
    free(buffer);
    return 0;
}