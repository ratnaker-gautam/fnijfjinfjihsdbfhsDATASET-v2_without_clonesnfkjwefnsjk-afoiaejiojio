//Gemma-7B DATASET v1.0 Category: Classical Circuit Simulator ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159

// Define the circuit elements
#define R1 10
#define R2 22
#define C1 100
#define L1 2

// Define the time constants
#define T 0.001
#define T_SIM 10

// Define the initial conditions
#define V1 5
#define I1 2

// Global variables
double v_out, i_out, t, v_source, i_source;

void main()
{
    // Initialize the time
    t = 0;

    // Simulate for the specified time
    for (int n = 0; n < T_SIM; n++)
    {
        // Calculate the voltage source
        v_source = V1 * sin(2 * PI * 500 * t);

        // Calculate the current source
        i_source = I1 * sin(2 * PI * 500 * t);

        // Calculate the voltage across R1
        v_out = v_source * R1 / (R1 + R2);

        // Calculate the current flowing through L1
        i_out = i_source * L1 / (R1 + R2);

        // Increment the time
        t += T;
    }

    // Print the results
    printf("Time: %.3f seconds\n", t);
    printf("Voltage across R1: %.2f volts\n", v_out);
    printf("Current flowing through L1: %.2f amps\n", i_out);
}