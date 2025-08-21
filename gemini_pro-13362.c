//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>
#include <fftw3.h>

// Define some complex data types
typedef double complex cdouble;
typedef float complex cfloat;

// Define a complex FFT function
void fft(cdouble *x, cdouble *y, int n) {
  // Create an FFT plan
  fftw_plan plan = fftw_plan_dft_1d(n, (fftw_complex *)x, (fftw_complex *)y, FFTW_FORWARD, FFTW_ESTIMATE);

  // Execute the FFT
  fftw_execute(plan);

  // Destroy the FFT plan
  fftw_destroy_plan(plan);
}

// Define an inverse complex FFT function
void ifft(cdouble *x, cdouble *y, int n) {
  // Create an FFT plan
  fftw_plan plan = fftw_plan_dft_1d(n, (fftw_complex *)x, (fftw_complex *)y, FFTW_BACKWARD, FFTW_ESTIMATE);

  // Execute the FFT
  fftw_execute(plan);

  // Destroy the FFT plan
  fftw_destroy_plan(plan);
}

// Define a function to generate a complex sinusoid
cdouble sinusoid(double frequency, double phase, double time) {
  return cexp(2 * M_PI * I * (frequency * time + phase));
}

// Define a function to generate a complex square wave
cdouble square(double frequency, double phase, double time) {
  return cexp(2 * M_PI * I * (frequency * time + phase)) * (1 - 2 * (int)(time * frequency) % 2);
}

// Define a function to generate a complex triangle wave
cdouble triangle(double frequency, double phase, double time) {
  return cexp(2 * M_PI * I * (frequency * time + phase)) * fabs(time * frequency - (int)(time * frequency));
}

// Define a function to generate a complex sawtooth wave
cdouble sawtooth(double frequency, double phase, double time) {
  return cexp(2 * M_PI * I * (frequency * time + phase)) * (time * frequency - (int)(time * frequency));
}

// Define a function to generate a complex noise signal
cdouble noise(double amplitude) {
  return amplitude * (double)rand() / RAND_MAX;
}

// Define a function to plot a complex signal
void plot(const cdouble *x, int n) {
  // Create a gnuplot script
  FILE *gp = popen("gnuplot -persist", "w");

  // Plot the real and imaginary parts of the signal
  fprintf(gp, "set yr [-1.2:1.2]\n");
  fprintf(gp, "plot '-' with lines title 'Real'\n");
  for (int i = 0; i < n; i++) {
    fprintf(gp, "%d %f\n", i, creal(x[i]));
  }
  fprintf(gp, "e\n");

  fprintf(gp, "plot '-' with lines title 'Imag'\n");
  for (int i = 0; i < n; i++) {
    fprintf(gp, "%d %f\n", i, cimag(x[i]));
  }
  fprintf(gp, "e\n");

  // Close the gnuplot script
  pclose(gp);
}

// Define a function to test the FFT and IFFT functions
void test_fft_ifft(cdouble *x, cdouble *y, int n) {
  // Generate a random signal
  for (int i = 0; i < n; i++) {
    x[i] = noise(1.0);
  }

  // Perform the FFT
  fft(x, y, n);

  // Perform the IFFT
  ifft(y, x, n);

  // Plot the original and reconstructed signals
  plot(x, n);
  plot(y, n);
}

// Define a function to test the sinusoid, square, triangle, sawtooth, and noise functions
void test_waveforms(cdouble *x, cdouble *y, int n) {
  // Generate a sinusoid
  for (int i = 0; i < n; i++) {
    x[i] = sinusoid(1.0, 0.0, (double)i / n);
  }

  // Perform the FFT
  fft(x, y, n);

  // Plot the sinusoid
  plot(x, n);

  // Generate a square wave
  for (int i = 0; i < n; i++) {
    x[i] = square(1.0, 0.0, (double)i / n);
  }

  // Perform the FFT
  fft(x, y, n);

  // Plot the square wave
  plot(x, n);

  // Generate a triangle wave
  for (int i = 0; i < n; i++) {
    x[i] = triangle(1.0, 0.0, (double)i / n);
  }

  // Perform the FFT
  fft(x, y, n);

  // Plot the triangle wave
  plot(x, n);

  // Generate a sawtooth wave
  for (int i = 0; i < n; i++) {
    x[i] = sawtooth(1.0, 0.0, (double)i / n);
  }

  // Perform the FFT
  fft(x, y, n);

  // Plot the sawtooth wave
  plot(x, n);

  // Generate a noise signal
  for (int i = 0; i < n; i++) {
    x[i] = noise(1.0);
  }

  // Perform the FFT
  fft(x, y, n);

  // Plot the noise signal
  plot(x, n);
}

// Main function
int main() {
  // Define the size of the signal
  const int n = 1024;

  // Allocate memory for the signal and its FFT
  cdouble *x = (cdouble *)malloc(n * sizeof(cdouble));
  cdouble *y = (cdouble *)malloc(n * sizeof(cdouble));

  // Test the FFT and IFFT functions
  test_fft_ifft(x, y, n);

  // Test the sinusoid, square, triangle, sawtooth, and noise functions
  test_waveforms(x, y, n);

  // Free the memory allocated for the signal and its FFT
  free(x);
  free(y);

  return 0;
}