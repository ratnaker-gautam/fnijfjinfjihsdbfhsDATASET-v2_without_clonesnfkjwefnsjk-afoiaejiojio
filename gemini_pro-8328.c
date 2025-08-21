//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>
#include <stdbool.h>

#define PI 3.14159265358979323846

// Function to generate a sinusoid
double sinusoid(double frequency, double amplitude, double phase, double t) {
  return amplitude * sin(2 * PI * frequency * t + phase);
}

// Function to generate a square wave
double square_wave(double frequency, double amplitude, double t) {
  return amplitude * signbit(sin(2 * PI * frequency * t));
}

// Function to generate a triangle wave
double triangle_wave(double frequency, double amplitude, double t) {
  return amplitude * (fabs(fmod(2 * PI * frequency * t, 2 * PI)) - PI) / PI;
}

// Function to generate a sawtooth wave
double sawtooth_wave(double frequency, double amplitude, double t) {
  return amplitude * (fmod(2 * PI * frequency * t, 2 * PI) / PI - 0.5);
}

// Function to plot a waveform
void plot_waveform(double *waveform, int length, double fs) {
  for (int i = 0; i < length; i++) {
    printf("%f\n", waveform[i]);
  }
}

int main() {
  // Set the sampling rate
  double fs = 1000;

  // Set the duration of the waveform
  double duration = 1;

  // Set the number of samples
  int length = fs * duration;

  // Set the frequency of the waveform
  double frequency = 100;

  // Set the amplitude of the waveform
  double amplitude = 1;

  // Set the phase of the waveform
  double phase = 0;

  // Generate a sinusoid waveform
  double *waveform = malloc(length * sizeof(double));
  for (int i = 0; i < length; i++) {
    waveform[i] = sinusoid(frequency, amplitude, phase, i / fs);
  }

  // Plot the waveform
  plot_waveform(waveform, length, fs);

  // Free the waveform
  free(waveform);

  return 0;
}