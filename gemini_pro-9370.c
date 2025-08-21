//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the constants
#define PI 3.14159265358979323846
#define N 1024

// Define the function prototypes
double sinc(double x);
double rectangular(double x);
double triangular(double x);
double hamming(double x);
double hanning(double x);
double blackman(double x);

// Define the main function
int main() {
  // Create the arrays to store the samples
  double x[N];
  double y_sinc[N];
  double y_rectangular[N];
  double y_triangular[N];
  double y_hamming[N];
  double y_hanning[N];
  double y_blackman[N];

  // Generate the samples
  for (int i = 0; i < N; i++) {
    x[i] = 2 * PI * i / N;
  }

  // Calculate the sinc function
  for (int i = 0; i < N; i++) {
    y_sinc[i] = sinc(x[i]);
  }

  // Calculate the rectangular function
  for (int i = 0; i < N; i++) {
    y_rectangular[i] = rectangular(x[i]);
  }

  // Calculate the triangular function
  for (int i = 0; i < N; i++) {
    y_triangular[i] = triangular(x[i]);
  }

  // Calculate the hamming function
  for (int i = 0; i < N; i++) {
    y_hamming[i] = hamming(x[i]);
  }

  // Calculate the hanning function
  for (int i = 0; i < N; i++) {
    y_hanning[i] = hanning(x[i]);
  }

  // Calculate the blackman function
  for (int i = 0; i < N; i++) {
    y_blackman[i] = blackman(x[i]);
  }

  // Print the results
  for (int i = 0; i < N; i++) {
    printf("%f %f %f %f %f %f %f\n", x[i], y_sinc[i], y_rectangular[i], y_triangular[i], y_hamming[i], y_hanning[i], y_blackman[i]);
  }

  return 0;
}

// Define the sinc function
double sinc(double x) {
  if (x == 0) {
    return 1;
  } else {
    return sin(x) / x;
  }
}

// Define the rectangular function
double rectangular(double x) {
  if (x >= -0.5 && x <= 0.5) {
    return 1;
  } else {
    return 0;
  }
}

// Define the triangular function
double triangular(double x) {
  if (x < 0) {
    return 1 + x;
  } else if (x <= 1) {
    return 1 - x;
  } else {
    return 0;
  }
}

// Define the hamming function
double hamming(double x) {
  return 0.54 - 0.46 * cos(2 * PI * x);
}

// Define the hanning function
double hanning(double x) {
  return 0.5 - 0.5 * cos(2 * PI * x);
}

// Define the blackman function
double blackman(double x) {
  return 0.42 - 0.5 * cos(2 * PI * x) + 0.08 * cos(4 * PI * x);
}