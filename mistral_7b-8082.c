//MISTRAL-7B DATASET v1.0 Category: Digital signal processing ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>
#include <math.h>

#define PI 3.14159265358979323846
#define SAMPLE_RATE 8000
#define N 1024
#define WINDOW_SIZE 512

typedef complex double cplx;

void hann_window(float *buffer, int size) {
    for (int i = 0; i < size; i++) {
        buffer[i] *= 0.5 * (1.0 - cos(2.0 * PI * i / size));
    }
}

void generate_sine_wave(float *buffer, int size, float frequency) {
    for (int i = 0; i < size; i++) {
        buffer[i] = sin(2.0 * PI * frequency * i / SAMPLE_RATE);
    }
}

void mix_signals(float *input1, float *input2, float *output, int size) {
    for (int i = 0; i < size; i++) {
        output[i] = input1[i] + input2[i];
    }
}

void downsample_by_two(float *input, float *output, int size) {
    for (int i = 0; i < size; i += 2) {
        output[i / 2] = (input[i] + input[i + 1]) / 2.0;
    }
}

int main() {
    float *input1, *input2, *output1, *output2;

    input1 = (float *)calloc(N, sizeof(float));
    input2 = (float *)calloc(N, sizeof(float));
    output1 = (float *)calloc(WINDOW_SIZE, sizeof(float));
    output2 = (float *)calloc(WINDOW_SIZE / 2, sizeof(float));

    generate_sine_wave(input1, N, 440.0);
    generate_sine_wave(input2, N, 880.0);

    hann_window(output1, WINDOW_SIZE);

    mix_signals(input1, input2, output1, WINDOW_SIZE);

    downsample_by_two(output1, output2, WINDOW_SIZE);

    for (int i = 0; i < WINDOW_SIZE / 2; i++) {
        printf("Output %d: %.6f\n", i, creal(output2[i]));
    }

    free(input1);
    free(input2);
    free(output1);
    free(output2);

    return 0;
}