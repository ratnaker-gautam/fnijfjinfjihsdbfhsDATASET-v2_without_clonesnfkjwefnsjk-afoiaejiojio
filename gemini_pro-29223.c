//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: creative
#include <stdio.h>
#include <stdlib.h>

// Function to calculate the convolution of two signals
void convolution(int *x, int *h, int *y, int N) {
  for (int n = 0; n < N; n++) {
    y[n] = 0;
    for (int k = 0; k <= n; k++) {
      y[n] += x[k] * h[n - k];
    }
  }
}

// Function to generate a random signal of length N
void generate_random_signal(int *x, int N) {
  for (int n = 0; n < N; n++) {
    x[n] = rand() % 100;
  }
}

// Function to print the signal
void print_signal(int *x, int N) {
  for (int n = 0; n < N; n++) {
    printf("%d ", x[n]);
  }
  printf("\n");
}

int main() {
  // Define the length of the signals
  int N = 100;

  // Generate two random signals
  int x[N], h[N], y[N];
  generate_random_signal(x, N);
  generate_random_signal(h, N);

  // Calculate the convolution of the two signals
  convolution(x, h, y, N);

  // Print the original signals and the convolution result
  printf("Signal x:\n");
  print_signal(x, N);
  printf("\n");

  printf("Signal h:\n");
  print_signal(h, N);
  printf("\n");

  printf("Convolution result y:\n");
  print_signal(y, N);

  return 0;
}