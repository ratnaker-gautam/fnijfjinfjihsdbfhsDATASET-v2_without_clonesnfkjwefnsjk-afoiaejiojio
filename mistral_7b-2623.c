//MISTRAL-7B DATASET v1.0 Category: Digital signal processing ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define SAMPLE_RATE 8000
#define N_SAMPLES (5 * SAMPLE_RATE)
#define WINDOW_SIZE 1024

typedef complex double cplx;

void hanning_window(float *buffer, int size) {
    int i;
    float factor = 0.5;
    for (i = 0; i < size; i++) {
        buffer[i] *= factor * (1 - cos(2 * M_PI * i / (float)size));
    }
}

void generate_sine_wave(cplx *buf, int num_samples, double freq, double amp) {
    int i;
    for (i = 0; i < num_samples; i++) {
        buf[i] = amp * cexp(I * 2 * M_PI * freq * i / SAMPLE_RATE);
    }
}

int main() {
    int i;
    float *input_buffer, *output_buffer;
    cplx *input_complex, *output_complex;

    input_buffer = (float *)calloc(N_SAMPLES, sizeof(float));
    output_buffer = (float *)calloc(N_SAMPLES, sizeof(float));
    input_complex = (cplx *)calloc(N_SAMPLES, sizeof(cplx));
    output_complex = (cplx *)calloc(N_SAMPLES, sizeof(cplx));

    if (!input_buffer || !output_buffer || !input_complex || !output_complex) {
        fprintf(stderr, "Failed to allocate memory\n");
        exit(1);
    }

    generate_sine_wave(input_complex, N_SAMPLES, 440.0, 1.0);
    hanning_window(input_buffer, WINDOW_SIZE);
    for (i = 0; i < WINDOW_SIZE; i++) {
        output_buffer[i] = creal(input_complex[i] * input_buffer[i]);
    }

    for (i = 0; i < WINDOW_SIZE; i++) {
        printf("%f\n", output_buffer[i]);
    }

    free(input_buffer);
    free(output_buffer);
    free(input_complex);
    free(output_complex);

    return 0;
}