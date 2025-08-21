//Gemma-7B DATASET v1.0 Category: Classical Circuit Simulator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the circuit parameters
#define R1 10
#define R2 22
#define C1 0.1
#define V1 5

// Define the time constants
#define T 0.001
#define Ts 0.01

// Define the nodal voltages and currents
double v1 = 0;
double v2 = 0;
double i1 = 0;
double i2 = 0;

// Calculate the nodal voltages and currents
void calculate()
{
    // Calculate the voltage across R1
    v1 = V1 * (R2 / (R1 + R2));

    // Calculate the current through R1
    i1 = v1 / R1;

    // Calculate the voltage across R2
    v2 = V1 - v1;

    // Calculate the current through R2
    i2 = v2 / R2;
}

// Simulate the circuit
void simulate()
{
    // Calculate the nodal voltages and currents at each time step
    for (int n = 0; n < 1000; n++)
    {
        calculate();

        // Print the nodal voltages and currents
        printf("Time: %.3f, V1: %.2f, V2: %.2f, I1: %.2f, I2: %.2f\n", n * Ts, v1, v2, i1, i2);
    }
}

int main()
{
    // Simulate the circuit
    simulate();

    return 0;
}