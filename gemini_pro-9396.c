//GEMINI-pro DATASET v1.0 Category: Audio processing ; Style: Alan Turing
/* A harmonic oscillator with time-varying damping. */

#include <stdio.h>
#include <math.h>

/* The sampling rate. */
#define SR 44100

/* The number of samples. */
#define N 1024

/* The time step. */
#define DT 1.0 / SR

/* The mass. */
#define M 1.0

/* The spring constant. */
#define K 100.0

/* The damping coefficient. */
#define B 0.1

/* The driving force. */
#define F 0.0

/* The position. */
double x[N];

/* The velocity. */
double v[N];

/* The acceleration. */
double a[N];

/* The damping coefficient. */
double b[N];

/* The driving force. */
double f[N];

int main() {
  /* Initialize the system. */
  for (int i = 0; i < N; i++) {
    x[i] = 0.0;
    v[i] = 0.0;
    a[i] = 0.0;
    b[i] = B;
    f[i] = F;
  }

  /* Integrate the system. */
  for (int i = 0; i < N; i++) {
    /* Compute the acceleration. */
    a[i] = -K * x[i] - b[i] * v[i] + f[i];

    /* Update the velocity. */
    v[i] += a[i] * DT;

    /* Update the position. */
    x[i] += v[i] * DT;
  }

  /* Write the output to a file. */
  FILE *fp = fopen("output.txt", "w");
  for (int i = 0; i < N; i++) {
    fprintf(fp, "%f\n", x[i]);
  }
  fclose(fp);

  return 0;
}