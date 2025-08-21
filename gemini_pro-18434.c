//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: curious
#include <stdio.h>
#include <math.h>

#define N 1024
#define PI 3.14159265358979323846

int main() {
  float x[N], y[N];
  float w[N];
  float X[N], Y[N];
  
  // Initialize the input signal x[n]
  for (int n = 0; n < N; n++) {
    x[n] = sin(2 * PI * 100 * n / N) + 0.5 * sin(2 * PI * 400 * n / N);
  }
  
  // Design a Hamming window
  for (int n = 0; n < N; n++) {
    w[n] = 0.54 - 0.46 * cos(2 * PI * n / (N - 1));
  }
  
  // Apply the window to the input signal
  for (int n = 0; n < N; n++) {
    x[n] *= w[n];
  }
  
  // Compute the DFT of the windowed signal
  for (int k = 0; k < N; k++) {
    X[k] = 0;
    Y[k] = 0;
    for (int n = 0; n < N; n++) {
      X[k] += x[n] * cos(2 * PI * k * n / N);
      Y[k] += x[n] * sin(2 * PI * k * n / N);
    }
  }
  
  // Compute the magnitude and phase of the DFT
  float mag[N], phase[N];
  for (int k = 0; k < N; k++) {
    mag[k] = sqrt(X[k] * X[k] + Y[k] * Y[k]);
    phase[k] = atan2(Y[k], X[k]);
  }
  
  // Plot the magnitude and phase of the DFT
  printf("Magnitude of the DFT:\n");
  for (int k = 0; k < N; k++) {
    printf("%f\n", mag[k]);
  }
  
  printf("\nPhase of the DFT:\n");
  for (int k = 0; k < N; k++) {
    printf("%f\n", phase[k]);
  }
  
  return 0;
}