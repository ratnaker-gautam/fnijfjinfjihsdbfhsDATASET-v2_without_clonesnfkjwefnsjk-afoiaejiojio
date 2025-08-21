//GEMINI-pro DATASET v1.0 Category: Benchmarking ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define RAND_MAX_T ((unsigned int) 0xFFFFFFFFU)

unsigned int rand32(void) {
  return ((unsigned int) rand() | ((unsigned int) rand() << 16U));
}

double rand01(void) {
  return (double) rand32() / (double) RAND_MAX_T;
}

double fx(double x) {
  return pow(x, 3.0) + 2.0 * pow(x, 2.0) - 1.0;
}

double trapezoidal(double a, double b, unsigned int n) {
  double h = (b - a) / (double) n;
  double sum = fx(a) + fx(b);
  for (unsigned int i = 1U; i < n; ++i) {
    sum += 2.0 * fx(a + (double) i * h);
  }
  return (h / 2.0) * sum;
}

double montecarlo(double a, double b, unsigned int n) {
  double sum = 0.0;
  for (unsigned int i = 0U; i < n; ++i) {
    double x = a + rand01() * (b - a);
    sum += fx(x);
  }
  return (b - a) * sum / (double) n;
}

int main(void) {
  double a = -1.0, b = 1.0;
  unsigned int n = 1000000U;
  clock_t start, end;

  start = clock();
  double trapezoidal_result = trapezoidal(a, b, n);
  end = clock();
  double trapezoidal_time = (double) (end - start) / CLOCKS_PER_SEC;

  start = clock();
  double montecarlo_result = montecarlo(a, b, n);
  end = clock();
  double montecarlo_time = (double) (end - start) / CLOCKS_PER_SEC;

  printf("Trapezoidal Integral Result: %f\n", trapezoidal_result);
  printf("Trapezoidal Integral Time: %f seconds\n", trapezoidal_time);
  printf("Monte Carlo Integral Result: %f\n", montecarlo_result);
  printf("Monte Carlo Integral Time: %f seconds\n", montecarlo_time);

  return 0;
}