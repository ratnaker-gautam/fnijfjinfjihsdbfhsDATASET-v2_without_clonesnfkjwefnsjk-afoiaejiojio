//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>
#include <math.h>

#define PI 3.14159265358979323846

// Function to generate a complex sinusoid
complex double sinusoid(double f, double t) {
  return cexp(2 * PI * I * f * t);
}

// Function to generate a complex Gaussian pulse
complex double gaussian(double sigma, double t) {
  return cexp(-(t * t) / (2 * sigma * sigma));
}

// Function to generate a complex white noise signal
complex double white_noise(double sigma) {
  return sigma * (1 + 2 * I) * cexp(2 * PI * I * rand() / RAND_MAX);
}

// Function to perform a convolution between two complex signals
complex double *convolve(complex double *x, int nx, complex double *h, int nh) {
  int n = nx + nh - 1;
  complex double *y = malloc(n * sizeof(complex double));
  for (int i = 0; i < n; i++) {
    y[i] = 0;
    for (int j = 0; j < nx; j++) {
      if (i - j >= 0 && i - j < nh) {
        y[i] += x[j] * h[i - j];
      }
    }
  }
  return y;
}

// Function to plot a complex signal
void plot(complex double *x, int n) {
  FILE *fp = fopen("signal.txt", "w");
  for (int i = 0; i < n; i++) {
    fprintf(fp, "%f %f\n", creal(x[i]), cimag(x[i]));
  }
  fclose(fp);
}

int main() {
  // Define the parameters of the sinusoid
  double f = 10; // Frequency
  double t = 0; // Time
  double dt = 0.01; // Time step

  // Generate the sinusoid
  complex double *x = malloc(1000 * sizeof(complex double));
  for (int i = 0; i < 1000; i++) {
    x[i] = sinusoid(f, t);
    t += dt;
  }

  // Define the parameters of the Gaussian pulse
  double sigma = 1; // Standard deviation
  double t0 = 500; // Center time

  // Generate the Gaussian pulse
  complex double *h = malloc(1000 * sizeof(complex double));
  for (int i = 0; i < 1000; i++) {
    t = i * dt;
    h[i] = gaussian(sigma, t - t0);
  }

  // Perform the convolution
  complex double *y = convolve(x, 1000, h, 1000);

  // Plot the signals
  plot(x, 1000);
  plot(h, 1000);
  plot(y, 2000);

  // Free the allocated memory
  free(x);
  free(h);
  free(y);

  return 0;
}