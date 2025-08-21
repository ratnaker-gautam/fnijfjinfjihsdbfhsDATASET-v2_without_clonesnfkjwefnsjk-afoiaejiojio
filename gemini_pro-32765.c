//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

// Define the complex data type
typedef struct {
  double real;
  double imag;
} complex_t;

// Define the filter coefficients
const double b[5] = {0.25, 0.5, 0.25, 0.0, 0.0};
const double a[5] = {1.0, -1.5, 1.0, -0.5, 0.25};

// Define the input signal
const double x[100] = {
  0.0, 0.1, 0.2, 0.3, 0.4, 0.5, 0.6, 0.7, 0.8, 0.9,
  1.0, 1.1, 1.2, 1.3, 1.4, 1.5, 1.6, 1.7, 1.8, 1.9,
  2.0, 2.1, 2.2, 2.3, 2.4, 2.5, 2.6, 2.7, 2.8, 2.9,
  3.0, 3.1, 3.2, 3.3, 3.4, 3.5, 3.6, 3.7, 3.8, 3.9,
  4.0, 4.1, 4.2, 4.3, 4.4, 4.5, 4.6, 4.7, 4.8, 4.9,
  5.0, 5.1, 5.2, 5.3, 5.4, 5.5, 5.6, 5.7, 5.8, 5.9,
  6.0, 6.1, 6.2, 6.3, 6.4, 6.5, 6.6, 6.7, 6.8, 6.9,
  7.0, 7.1, 7.2, 7.3, 7.4, 7.5, 7.6, 7.7, 7.8, 7.9,
  8.0, 8.1, 8.2, 8.3, 8.4, 8.5, 8.6, 8.7, 8.8, 8.9,
  9.0, 9.1, 9.2, 9.3, 9.4, 9.5, 9.6, 9.7, 9.8, 9.9
};

// Define the output signal
double y[100];

// Function to perform the convolution
void convolve(const double *x, const double *b, double *y, int N) {
  for (int n = 0; n < N; n++) {
    y[n] = 0.0;
    for (int k = 0; k < N; k++) {
      y[n] += x[k] * b[n - k];
    }
  }
}

// Function to apply the filter to the input signal
void filter(const double *x, const double *a, const double *b, double *y, int N) {
  // Allocate memory for the intermediate signal
  double *z = (double *)malloc(N * sizeof(double));

  // Perform the convolution
  convolve(x, b, z, N);

  // Perform the filtering
  for (int n = 0; n < N; n++) {
    y[n] = 0.0;
    for (int k = 0; k < N; k++) {
      y[n] += a[k] * z[n - k];
    }
  }

  // Free the memory allocated for the intermediate signal
  free(z);
}

// Function to print the complex signal
void print_complex(const complex_t *x, int N) {
  for (int n = 0; n < N; n++) {
    printf("%f + %fi\n", x[n].real, x[n].imag);
  }
}

int main() {
  // Filter the input signal
  filter(x, a, b, y, 100);

  // Print the output signal
  for (int n = 0; n < 100; n++) {
    printf("%f\n", y[n]);
  }

  return 0;
}