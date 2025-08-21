//Falcon-180B DATASET v1.0 Category: Classical Circuit Simulator ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

// Define the circuit parameters
#define V1 5.0
#define V2 0.0
#define R1 1000.0
#define R2 2000.0
#define C1 1.0
#define C2 2.0

// Define the time step
#define STEP 0.001

// Define the number of time steps
#define STEPS 1000

// Define the time array
double t[STEPS];

// Define the voltage array
double v[STEPS][2];

void init() {
  int i;
  for (i = 0; i < STEPS; i++) {
    t[i] = i * STEP;
  }
}

void simulate() {
  int i;
  double v1, v2, dv1, dv2;

  // Initialize the voltages
  v[0][0] = V1;
  v[0][1] = V2;

  // Calculate the time derivative of the voltages
  for (i = 1; i < STEPS; i++) {
    dv1 = (V1 - v[i-1][0]) / R1;
    dv2 = (V2 - v[i-1][1]) / R2;
    v[i][0] = v[i-1][0] + dv1 * STEP;
    v[i][1] = v[i-1][1] + dv2 * STEP;
  }
}

void print() {
  int i;
  for (i = 0; i < STEPS; i++) {
    printf("%f %f\n", t[i], v[i][0]);
  }
}

int main() {
  init();
  simulate();
  print();
  return 0;
}