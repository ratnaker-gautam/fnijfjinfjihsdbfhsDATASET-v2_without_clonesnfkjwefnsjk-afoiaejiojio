//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <complex.h>

#define NUM_SAMPLES 1024
#define Fs 44100

// Generate a random signal
void generate_signal(float *signal, int num_samples) {
  for (int i = 0; i < num_samples; i++) {
    signal[i] = (float)rand() / (float)RAND_MAX * 2 - 1;
  }
}

// Apply a moving average filter to the signal
void moving_average_filter(float *signal, int num_samples, int window_size) {
  for (int i = window_size / 2; i < num_samples - window_size / 2; i++) {
    float sum = 0;
    for (int j = -window_size / 2; j <= window_size / 2; j++) {
      sum += signal[i + j];
    }
    signal[i] = sum / window_size;
  }
}

// Apply a Fourier transform to the signal
void fourier_transform(float *signal, int num_samples, float *magnitude, float *phase) {
  for (int i = 0; i < num_samples; i++) {
    float real = 0;
    float imag = 0;
    for (int j = 0; j < num_samples; j++) {
      real += signal[j] * cos(2 * M_PI * i * j / num_samples);
      imag += signal[j] * sin(2 * M_PI * i * j / num_samples);
    }
    magnitude[i] = sqrt(real * real + imag * imag);
    phase[i] = atan2(imag, real);
  }
}

// Plot the signal and its Fourier transform
void plot_signal(float *signal, int num_samples) {
  for (int i = 0; i < num_samples; i++) {
    printf("%f\n", signal[i]);
  }
}

void plot_fourier_transform(float *magnitude, float *phase, int num_samples) {
  for (int i = 0; i < num_samples; i++) {
    printf("%f\n", magnitude[i]);
  }
  for (int i = 0; i < num_samples; i++) {
    printf("%f\n", phase[i]);
  }
}

int main() {
  srand(time(NULL));

  float signal[NUM_SAMPLES];
  float magnitude[NUM_SAMPLES];
  float phase[NUM_SAMPLES];

  generate_signal(signal, NUM_SAMPLES);
  moving_average_filter(signal, NUM_SAMPLES, 10);
  fourier_transform(signal, NUM_SAMPLES, magnitude, phase);

  plot_signal(signal, NUM_SAMPLES);
  plot_fourier_transform(magnitude, phase, NUM_SAMPLES);

  return 0;
}