//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1024 //Number of samples
#define FS 44100 //Sampling frequency
#define PI 3.14159265358979323846

int main() {
  float x[N], y[N], z[N]; //Arrays to hold time-domain signals
  float X[N/2], Y[N/2], Z[N/2]; //Arrays to hold frequency-domain signals
  float theta, phi, r; //Variables for Euler angles
  float t; //Time variable
  int i, j; //Loop variables

  //Generate a sine wave
  for(i=0; i<N; i++) {
    t = (float)i/FS;
    x[i] = sin(2*PI*200*t);
  }

  //Perform FFT
  for(j=0; j<N/2; j++) {
    theta = (2*PI*j)/N;
    r = 0;
    for(i=0; i<N; i++) {
      phi = (2*PI*i*j)/N;
      r += x[i]*cos(theta-phi);
    }
    X[j] = r;
  }

  //Perform IFFT
  for(j=0; j<N/2; j++) {
    theta = (2*PI*j)/N;
    r = 0;
    for(i=0; i<N/2; i++) {
      phi = (2*PI*i*j)/N;
      r += X[i]*cos(theta-phi);
    }
    y[j*2] = r*sqrt(N/2);
    y[j*2+1] = 0;
  }

  //Plot the results
  for(i=0; i<N/2; i++) {
    printf("%d %f\n", i, y[i*2]);
  }

  return 0;
}