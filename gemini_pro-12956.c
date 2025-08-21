//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: complex
#include <complex.h>
#include <math.h>
#include <stdio.h>

int main() {
  // Define the input signal.
  const double fs = 1000;  // Sampling frequency.
  const int N = 1024;  // Number of samples.
  double t[N];            // Time vector.
  double x_real[N];      // Real part of the input signal.
  double x_imag[N];      // Imaginary part of the input signal.
  for (int n = 0; n < N; n++) {
    t[n] = n / fs;
    x_real[n] = sin(2 * M_PI * 100 * t[n]);
    x_imag[n] = cos(2 * M_PI * 100 * t[n]);
  }

  // Define the filter coefficients.
  const int M = 100;  // Filter order.
  double h_real[M];  // Real part of the filter coefficients.
  double h_imag[M];  // Imaginary part of the filter coefficients.
  for (int i = 0; i < M; i++) {
    h_real[i] = 0.5 * (1.0 - cos(2 * M_PI * i / (M - 1)));
    h_imag[i] = 0;
  }

  // Perform the convolution.
  double y_real[N + M - 1];  // Real part of the output signal.
  double y_imag[N + M - 1];  // Imaginary part of the output signal.
  for (int n = 0; n < N + M - 1; n++) {
    y_real[n] = 0;
    y_imag[n] = 0;
    for (int i = 0; i < M; i++) {
      int m = n - i;
      if (m < 0 || m >= N) {
        continue;
      }
      y_real[n] += h_real[i] * x_real[m] - h_imag[i] * x_imag[m];
      y_imag[n] += h_imag[i] * x_real[m] + h_real[i] * x_imag[m];
    }
  }

  // Plot the input and output signals.
  FILE *fp = fopen("output.csv", "w");
  fprintf(fp, "t,x_real,x_imag,y_real,y_imag\n");
  for (int n = 0; n < N + M - 1; n++) {
    fprintf(fp, "%f,%f,%f,%f,%f\n", t[n], x_real[n], x_imag[n], y_real[n], y_imag[n]);
  }
  fclose(fp);

  return 0;
}