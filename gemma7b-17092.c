//Gemma-7B DATASET v1.0 Category: Classical Circuit Simulator ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the circuit parameters
#define R1 10
#define R2 22
#define C1 0.01
#define V1 5

// Define the time constant
#define tau 0.05

// Define the time vector
double time[1000];

// Define the voltage across capacitor
double voltage[1000];

// Calculate the time vector
void calculate_time()
{
  for (int i = 0; i < 1000; i++)
  {
    time[i] = i * tau;
  }
}

// Calculate the voltage across capacitor
void calculate_voltage()
{
  for (int i = 0; i < 1000; i++)
  {
    voltage[i] = V1 * (1 - exp(-time[i] / R1 * C1));
  }
}

// Plot the voltage across capacitor
void plot_voltage()
{
  for (int i = 0; i < 1000; i++)
  {
    printf("%f ", voltage[i]);
  }
  printf("\n");
}

int main()
{
  // Calculate the time and voltage vectors
  calculate_time();
  calculate_voltage();

  // Plot the voltage across capacitor
  plot_voltage();

  return 0;
}