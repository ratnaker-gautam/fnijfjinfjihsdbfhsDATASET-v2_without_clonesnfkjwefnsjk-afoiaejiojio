//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define N 1000
#define Fs 44100
#define Fc 440

int main() {
  int i,j;
  float x[N];
  float y[N];
  float t;
  float dt;
  float f;
  float w;
  float sum;
  float sine_wave[N];

  dt = 1.0/Fs;
  t = 0.0;

  for(i=0;i<N;i++) {
    t += dt;
    x[i] = sin(2*M_PI*Fc*t);
  }

  for(i=0;i<N;i++) {
    sum = 0.0;
    for(j=0;j<N;j++) {
      sum += x[j]*exp(-2*M_PI*i*j/N);
    }
    y[i] = sum;
  }

  for(i=0;i<N;i++) {
    sum = 0.0;
    for(j=0;j<N;j++) {
      sum += y[j]*exp(2*M_PI*i*j/N);
    }
    sine_wave[i] = sum;
  }

  printf("Original signal:\n");
  for(i=0;i<N;i++) {
    printf("%f ",x[i]);
  }

  printf("\n\n");

  printf("Spectrum of signal:\n");
  for(i=0;i<N;i++) {
    printf("%f ",sine_wave[i]);
  }

  return 0;
}