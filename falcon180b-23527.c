//Falcon-180B DATASET v1.0 Category: Audio processing ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define SAMPLE_RATE 44100
#define SAMPLE_SIZE 1024
#define TWO_PI 6.283185307179586
#define PI 3.141592653589793

typedef struct {
    float real;
    float imag;
} complex_t;

void generate_sine_wave(float freq, float amplitude, int duration, FILE *fp) {
    int i;
    float phase = 0.0;
    complex_t sample;

    for (i = 0; i < SAMPLE_RATE * duration / SAMPLE_SIZE; i++) {
        sample.real = amplitude * sin(phase);
        sample.imag = 0.0;
        fwrite(&sample, sizeof(complex_t), 1, fp);
        phase += TWO_PI * freq / SAMPLE_RATE;
    }
}

void apply_low_pass_filter(FILE *in_fp, FILE *out_fp, float cutoff_freq) {
    int i, j;
    float alpha = 2.0 * PI * cutoff_freq / SAMPLE_RATE;
    complex_t in_sample, out_sample;

    for (i = 0; i < SAMPLE_RATE * 5; i++) {
        fread(&in_sample, sizeof(complex_t), 1, in_fp);
        out_sample.real = 0.0;
        out_sample.imag = 0.0;

        for (j = 0; j < i; j++) {
            out_sample.real += in_sample.real * cos(alpha * j) - in_sample.imag * sin(alpha * j);
            out_sample.imag += in_sample.real * sin(alpha * j) + in_sample.imag * cos(alpha * j);
        }

        fwrite(&out_sample, sizeof(complex_t), 1, out_fp);
    }
}

int main() {
    FILE *in_fp, *out_fp;
    float freq = 440.0;
    float amplitude = 0.5;
    float cutoff_freq = 1000.0;
    int duration = 5;

    in_fp = fopen("input.raw", "wb");
    out_fp = fopen("output.raw", "wb");

    if (in_fp == NULL || out_fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    generate_sine_wave(freq, amplitude, duration, in_fp);
    apply_low_pass_filter(in_fp, out_fp, cutoff_freq);

    fclose(in_fp);
    fclose(out_fp);

    return 0;
}