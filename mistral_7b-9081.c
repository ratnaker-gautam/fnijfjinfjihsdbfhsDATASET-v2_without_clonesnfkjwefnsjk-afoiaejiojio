//MISTRAL-7B DATASET v1.0 Category: Digital signal processing ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define PI 3.14159265358979323846
#define SAMPLE_RATE 44100
#define N 1024

typedef struct {
    float b[3];
    float a[3];
} IIR_filter;

void biquad_coefs(float omega, float Q, IIR_filter *filter) {
    float K = tan(omega * PI / 2.0);

    filter->a[0] = 1.0;
    filter->a[1] = -2.0 * cos(omega * PI) / (2.0 * Q) - 1.0;
    filter->a[2] = 1.0 - filter->a[1];

    filter->b[0] = 1.0 / (1.0 + K);
    filter->b[1] = 2.0 * filter->b[0] * cos(omega * PI) / (2.0 * Q);
    filter->b[2] = filter->b[0];
}

void process_audio_sample(float input, IIR_filter *filter) {
    float temp = filter->b[0] * input;
    for (int i = 0; i < 3; i++)
        temp += filter->b[i + 1] * filter->a[i] * input;

    filter->a[2] = filter->a[1];
    filter->a[1] = filter->a[0];
    filter->a[0] = input;

    input = temp;
}

int main() {
    float *buffer, *input, *output;
    IIR_filter filter;

    buffer = malloc(N * sizeof(float));
    input = calloc(N, sizeof(float));
    output = calloc(N, sizeof(float));

    float omega = 2 * PI / (float) N;
    biquad_coefs(omega, 0.5, &filter); // Q factor for Butterworth filter

    for (int i = 0; i < N; i++) {
        input[i] = sinf(2 * PI * i / (float) SAMPLE_RATE);
        process_audio_sample(input[i], &filter);
        output[i] = filter.a[0] * input[i];
    }

    FILE *file = fopen("output.wav", "wb");
    fwrite(output, sizeof(float), N, file);
    fclose(file);

    free(buffer);
    free(input);
    free(output);

    return 0;
}