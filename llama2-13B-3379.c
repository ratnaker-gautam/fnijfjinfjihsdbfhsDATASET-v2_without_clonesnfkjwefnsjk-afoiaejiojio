//LLAMA2-13B DATASET v1.0 Category: Bitwise operations ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Statistical Distributions

// Normal Distribution (Gaussian)
int norm_dist(int mean, int stddev, int x) {
  int r = 0;
  double norm = 0;
  for (int i = 0; i < 1000; i++) {
    r = (rand() % 1000) - 500; // Generate random values between -500 and 500
    norm += exp(-((r - mean) * (r - mean)) / (2 * stddev * stddev));
  }
  return (int)(norm / 1000);
}

// Exponential Distribution
int exp_dist(int rate, int x) {
  int r = 0;
  for (int i = 0; i < 1000; i++) {
    r = (rand() % 1000) - 500; // Generate random values between -500 and 500
    if (r < 0) {
      r = -r;
    }
    if (r > 0) {
      r = (int)(1 / (1 + exp(-rate * r)));
    }
  }
  return r;
}

// Binomial Distribution
int binom_dist(int n, int p, int x) {
  int r = 0;
  for (int i = 0; i < n; i++) {
    r += (rand() % 1000) % 2; // Generate random values between 0 and 1
    if (r == 1) {
      r = x;
    }
  }
  return r;
}

int main() {
  srand(time(NULL)); // Seed the random number generator

  // Example 1: Bitwise AND Operator
  int a = norm_dist(0, 10, 0);
  int b = norm_dist(0, 10, 0);
  int c = a & b;
  printf("Bitwise AND of two normal distributions: %d\n", c);

  // Example 2: Bitwise OR Operator
  a = exp_dist(2, 0);
  b = exp_dist(3, 0);
  c = a | b;
  printf("Bitwise OR of two exponential distributions: %d\n", c);

  // Example 3: Bitwise XOR Operator
  a = binom_dist(10, 0.5, 0);
  b = binom_dist(10, 0.5, 0);
  c = a ^ b;
  printf("Bitwise XOR of two binomial distributions: %d\n", c);

  return 0;
}