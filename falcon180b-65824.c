//Falcon-180B DATASET v1.0 Category: Audio processing ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define SAMPLE_RATE 44100
#define BLOCK_SIZE 1024
#define NUM_FILTERS 3

typedef struct {
    float freq;
    float q;
    float gain;
} filter_t;

void process_block(float *input, float *output, filter_t filters[NUM_FILTERS]) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        float sum = 0.0;
        for (int j = 0; j < NUM_FILTERS; j++) {
            float b0 = cos(2.0 * M_PI * filters[j].freq / SAMPLE_RATE);
            float b1 = -2.0 * b0;
            float b2 = b0;
            float a0 = 1.0 + b1 * filters[j].q + b2 * filters[j].q * filters[j].q;
            float a1 = -2.0 * b0;
            float a2 = b0 - b2 * filters[j].q + b1 * filters[j].q * filters[j].q;
            float y1 = a1 * input[i] + a2 * output[i] - b1 * output[i - 1] - b2 * output[i - 2];
            float y2 = a2 * input[i] - b1 * output[i - 1] + b2 * output[i - 2];
            output[i] = y1 + y2 * filters[j].gain;
            sum += output[i];
        }
        output[i] /= sum;
    }
}

int main() {
    float input[BLOCK_SIZE], output[BLOCK_SIZE];
    filter_t filters[NUM_FILTERS] = {
        {100.0, 0.5, 1.0},
        {200.0, 0.8, 0.5},
        {300.0, 0.2, 0.8}
    };

    for (int i = 0; i < BLOCK_SIZE; i++) {
        input[i] = sin(2.0 * M_PI * i / SAMPLE_RATE);
    }

    process_block(input, output, filters);

    for (int i = 0; i < BLOCK_SIZE; i++) {
        printf("%f\n", output[i]);
    }

    return 0;
}