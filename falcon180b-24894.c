//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

int main() {
  /* Initialize variables */
  int N = 1024; /* Length of signal */
  double fs = 44100; /* Sampling frequency */
  double fc = 1000; /* Cutoff frequency */
  double Ts = 1.0 / fs; /* Sampling period */

  /* Create time array */
  double *t = (double *) malloc(N * sizeof(double));
  for (int i = 0; i < N; i++) {
    t[i] = i * Ts;
  }

  /* Create signal */
  double *x = (double *) malloc(N * sizeof(double));
  for (int i = 0; i < N; i++) {
    x[i] = sin(2 * M_PI * 100 * t[i]);
  }

  /* Create filter coefficients */
  double *b = (double *) malloc(N * sizeof(double));
  double *a = (double *) malloc(N * sizeof(double));
  for (int i = 0; i < N; i++) {
    b[i] = 2 * cos(2 * M_PI * fc * t[i]) * cos(2 * M_PI * fs * t[i]) - 1;
    a[i] = 1;
  }

  /* Apply filter */
  double *y = (double *) malloc(N * sizeof(double));
  for (int i = 0; i < N; i++) {
    y[i] = b[i] * x[i] + a[i] * y[i - 1];
  }

  /* Plot signal and filtered signal */
  FILE *fp = fopen("signal.dat", "w");
  for (int i = 0; i < N; i++) {
    fprintf(fp, "%f %f\n", t[i], x[i]);
  }
  fclose(fp);

  fp = fopen("filtered_signal.dat", "w");
  for (int i = 0; i < N; i++) {
    fprintf(fp, "%f %f\n", t[i], y[i]);
  }
  fclose(fp);

  return 0;
}