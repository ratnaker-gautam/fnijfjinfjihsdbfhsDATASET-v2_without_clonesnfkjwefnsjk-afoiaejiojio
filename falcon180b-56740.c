//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1024 // number of samples
#define FS 44100 // sampling frequency

int main() {
  double x[N]; // input signal
  double y[N]; // output signal
  double h[N]; // impulse response
  
  // generate input signal
  for (int i = 0; i < N; i++) {
    x[i] = sin(2 * M_PI * i / (FS / 440));
  }
  
  // generate impulse response
  for (int i = 0; i < N; i++) {
    h[i] = 0;
  }
  h[0] = 1;
  
  // convolve input signal with impulse response
  for (int i = 0; i < N; i++) {
    y[i] = 0;
    for (int j = 0; j < N; j++) {
      y[i] += h[j] * x[(i - j + N) % N];
    }
  }
  
  // write output signal to file
  FILE *fp = fopen("output.raw", "wb");
  if (fp == NULL) {
    printf("Error: could not open output file.\n");
    exit(1);
  }
  for (int i = 0; i < N; i++) {
    fwrite(&y[i], sizeof(double), 1, fp);
  }
  fclose(fp);
  
  // print some statistics
  double mean = 0;
  for (int i = 0; i < N; i++) {
    mean += y[i];
  }
  mean /= N;
  double variance = 0;
  for (int i = 0; i < N; i++) {
    variance += pow(y[i] - mean, 2);
  }
  variance /= N;
  printf("Mean: %lf\n", mean);
  printf("Variance: %lf\n", variance);
  
  return 0;
}