//MISTRAL-7B DATASET v1.0 Category: Digital signal processing ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define N 1024
#define SAMPLE_RATE 44100
#define PI M_PI

typedef complex double cplx;

void generate_sine_wave(cplx *data, int num_samples, double amplitude, double frequency) {
    int i;
    for (i = 0; i < num_samples; i++) {
        data[i] = amplitude * cexp(I * 2 * PI * frequency * i / SAMPLE_RATE);
    }
}

void downsample_by_2(cplx *input, cplx *output, int num_samples) {
    int i, skip = 1;
    for (i = 0; i < num_samples; i += skip) {
        output[i / 2] = input[i];
    }
}

int main() {
    cplx *input, *output;
    int i;

    input = (cplx *)calloc(N, sizeof(cplx));
    output = (cplx *)calloc(N / 2, sizeof(cplx));

    if (!input || !output) {
        fprintf(stderr, "Error allocating memory.\n");
        return 1;
    }

    generate_sine_wave(input, N, 1, 440); // Generate a 440 Hz sine wave

    downsample_by_2(input, output, N); // Downsample by 2

    for (i = 0; i < N / 2; i++) {
        printf("Output[%d] = %f + %fi\n", i, creal(output[i]), cimag(output[i]));
    }

    free(input);
    free(output);

    return 0;
}