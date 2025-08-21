//GEMINI-pro DATASET v1.0 Category: Educational ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 10000

double mean(double *data, int n) {
  double sum = 0;
  for (int i = 0; i < n; i++) {
    sum += data[i];
  }
  return sum / n;
}

double variance(double *data, int n) {
  double m = mean(data, n);
  double sum = 0;
  for (int i = 0; i < n; i++) {
    sum += pow(data[i] - m, 2);
  }
  return sum / (n - 1);
}

double standard_deviation(double *data, int n) {
  return sqrt(variance(data, n));
}

double covariance(double *data1, double *data2, int n) {
  double m1 = mean(data1, n);
  double m2 = mean(data2, n);
  double sum = 0;
  for (int i = 0; i < n; i++) {
    sum += (data1[i] - m1) * (data2[i] - m2);
  }
  return sum / (n - 1);
}

double correlation(double *data1, double *data2, int n) {
  return covariance(data1, data2, n) / (standard_deviation(data1, n) * standard_deviation(data2, n));
}

double linear_regression(double *data1, double *data2, int n, double *slope, double *intercept) {
  double m1 = mean(data1, n);
  double m2 = mean(data2, n);
  double cov = covariance(data1, data2, n);
  double var = variance(data1, n);
  *slope = cov / var;
  *intercept = m2 - (*slope * m1);
  return correlation(data1, data2, n);
}

int main() {
  double data1[N], data2[N];
  for (int i = 0; i < N; i++) {
    data1[i] = rand() / (double)RAND_MAX;
    data2[i] = rand() / (double)RAND_MAX;
  }

  printf("Mean of data1: %.4f\n", mean(data1, N));
  printf("Variance of data1: %.4f\n", variance(data1, N));
  printf("Standard deviation of data1: %.4f\n", standard_deviation(data1, N));

  printf("Mean of data2: %.4f\n", mean(data2, N));
  printf("Variance of data2: %.4f\n", variance(data2, N));
  printf("Standard deviation of data2: %.4f\n", standard_deviation(data2, N));

  printf("Covariance of data1 and data2: %.4f\n", covariance(data1, data2, N));
  printf("Correlation of data1 and data2: %.4f\n", correlation(data1, data2, N));

  double slope, intercept;
  printf("Linear regression of data1 on data2: y = %.4fx + %.4f\n", linear_regression(data1, data2, N, &slope, &intercept));

  return 0;
}