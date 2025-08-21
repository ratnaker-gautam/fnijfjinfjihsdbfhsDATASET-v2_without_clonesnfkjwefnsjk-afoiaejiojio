//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: complex
#include <complex.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define N 1024  // Number of samples
#define Fs 1000 // Sampling frequency (Hz)

typedef struct {
  float re;
  float im;
} complex_float;

// Function to generate a complex sinusoid
complex_float *generate_sinusoid(float freq, int duration) {
  complex_float *sinusoid = malloc(sizeof(complex_float) * duration);
  for (int i = 0; i < duration; i++) {
    sinusoid[i].re = sinf(2.0f * M_PI * freq * i / Fs);
    sinusoid[i].im = 0.0f;
  }
  return sinusoid;
}

// Function to apply a complex filter to a sinusoid
complex_float *apply_filter(complex_float *sinusoid, float cutoff_freq, int order) {
  // Create a filter kernel
  complex_float *filter_kernel = malloc(sizeof(complex_float) * order);
  float b = 1.0f / tanf(M_PI * cutoff_freq / Fs);
  for (int i = 0; i < order; i++) {
    filter_kernel[i].re = b / (1.0f + b * b);
    filter_kernel[i].im = 0.0f;
  }

  // Apply the filter
  complex_float *filtered_sinusoid = malloc(sizeof(complex_float) * N);
  for (int i = 0; i < N; i++) {
    filtered_sinusoid[i].re = 0.0f;
    filtered_sinusoid[i].im = 0.0f;
    for (int j = 0; j < order; j++) {
      filtered_sinusoid[i].re += filter_kernel[j].re * sinusoid[i - j].re - filter_kernel[j].im * sinusoid[i - j].im;
      filtered_sinusoid[i].im += filter_kernel[j].im * sinusoid[i - j].re + filter_kernel[j].re * sinusoid[i - j].im;
    }
  }

  // Free the filter kernel
  free(filter_kernel);

  return filtered_sinusoid;
}

// Function to plot the complex sinusoid and its filtered version
void plot_complex_signals(complex_float *sinusoid, complex_float *filtered_sinusoid) {
  // Plot the original sinusoid
  FILE *plot_file = fopen("original_sinusoid.csv", "w");
  for (int i = 0; i < N; i++) {
    fprintf(plot_file, "%f,%f\n", sinusoid[i].re, sinusoid[i].im);
  }
  fclose(plot_file);

  // Plot the filtered sinusoid
  plot_file = fopen("filtered_sinusoid.csv", "w");
  for (int i = 0; i < N; i++) {
    fprintf(plot_file, "%f,%f\n", filtered_sinusoid[i].re, filtered_sinusoid[i].im);
  }
  fclose(plot_file);
}

int main() {
  // Generate a complex sinusoid
  float freq = 100.0f;  // Frequency of the sinusoid (Hz)
  int duration = 1000;  // Duration of the sinusoid (samples)
  complex_float *sinusoid = generate_sinusoid(freq, duration);

  // Apply a complex filter to the sinusoid
  float cutoff_freq = 200.0f;  // Cutoff frequency of the filter (Hz)
  int order = 10;               // Order of the filter
  complex_float *filtered_sinusoid = apply_filter(sinusoid, cutoff_freq, order);

  // Plot the complex sinusoid and its filtered version
  plot_complex_signals(sinusoid, filtered_sinusoid);

  // Free the memory allocated for the complex sinusoids
  free(sinusoid);
  free(filtered_sinusoid);

  return 0;
}