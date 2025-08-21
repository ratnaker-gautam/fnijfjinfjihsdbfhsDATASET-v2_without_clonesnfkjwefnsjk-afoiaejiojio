//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_SAMPLES 1024
#define PI 3.14159265358979323846

void generate_sine_wave(float *samples, int num_samples, float frequency, float amplitude) {
  for (int i = 0; i < num_samples; i++) {
    samples[i] = amplitude * sin(2 * PI * frequency * i / num_samples);
  }
}

void apply_low_pass_filter(float *samples, int num_samples, float cutoff_frequency) {
  float b0 = 1.0 / (1.0 + tan(PI * cutoff_frequency / num_samples));
  float b1 = b0;
  float a1 = 2 * b0 * cos(2 * PI * cutoff_frequency / num_samples);
  float a2 = -b0;

  float x_n = 0.0;
  float x_n_1 = 0.0;
  float x_n_2 = 0.0;
  float y_n = 0.0;
  float y_n_1 = 0.0;
  float y_n_2 = 0.0;

  for (int i = 0; i < num_samples; i++) {
    x_n = samples[i];

    y_n = b0 * x_n + b1 * x_n_1 + b0 * x_n_2 - a1 * y_n_1 - a2 * y_n_2;

    y_n_2 = y_n_1;
    y_n_1 = y_n;
    x_n_2 = x_n_1;
    x_n_1 = x_n;

    samples[i] = y_n;
  }
}

void main() {
  float samples[NUM_SAMPLES];

  generate_sine_wave(samples, NUM_SAMPLES, 1000.0, 1.0);
  apply_low_pass_filter(samples, NUM_SAMPLES, 500.0);

  for (int i = 0; i < NUM_SAMPLES; i++) {
    printf("%f\n", samples[i]);
  }
}