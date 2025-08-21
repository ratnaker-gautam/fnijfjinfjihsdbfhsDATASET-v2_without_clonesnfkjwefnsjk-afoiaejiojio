//Gemma-7B DATASET v1.0 Category: Classical Circuit Simulator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_TIME 1000
#define SIMULATION_TIME 1000

// Define the circuit elements
#define R1 10
#define R2 22
#define C1 100
#define L1 10

// Define the circuit parameters
#define V1 5
#define I1 2

// Define the time constants
#define T_C 0.001
#define T_L 0.01

// Calculate the time vector
double t[SAMPLE_TIME];

// Calculate the voltage across R1
double v_r1[SAMPLE_TIME];

// Calculate the voltage across R2
double v_r2[SAMPLE_TIME];

// Calculate the current through L1
double i_l1[SAMPLE_TIME];

// Main simulation loop
int main()
{
  // Initialize the time vector
  for (int i = 0; i < SAMPLE_TIME; i++)
  {
    t[i] = i / SIMULATION_TIME * T_C;
  }

  // Calculate the voltage across R1
  for (int i = 0; i < SAMPLE_TIME; i++)
  {
    v_r1[i] = V1 * (1 - exp(-t[i] / R1 * C1));
  }

  // Calculate the voltage across R2
  for (int i = 0; i < SAMPLE_TIME; i++)
  {
    v_r2[i] = v_r1[i] * R2 / (R1 + R2);
  }

  // Calculate the current through L1
  for (int i = 0; i < SAMPLE_TIME; i++)
  {
    i_l1[i] = I1 * exp(-t[i] / L1);
  }

  // Display the results
  for (int i = 0; i < SAMPLE_TIME; i++)
  {
    printf("Time: %.3f, Voltage across R1: %.2f, Voltage across R2: %.2f, Current through L1: %.2f\n", t[i], v_r1[i], v_r2[i], i_l1[i]);
  }

  return 0;
}