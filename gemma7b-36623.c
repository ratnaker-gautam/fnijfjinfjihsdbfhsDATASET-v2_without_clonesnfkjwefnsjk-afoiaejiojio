//Gemma-7B DATASET v1.0 Category: Classical Circuit Simulator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define circuit parameters
#define R1 10
#define R2 20
#define R3 30
#define C1 100
#define V1 5

// Define time constants
#define T 0.001
#define N 1000

// Define nodal voltage and current variables
double v1 = 0, i1 = 0, v2 = 0, i2 = 0, v3 = 0, i3 = 0;

// Calculate nodal voltages and currents
void calculate()
{
    // Calculate voltage across R1
    v1 = V1 * (R2 / (R1 + R2));

    // Calculate current through R1
    i1 = v1 / R1;

    // Calculate voltage across R2
    v2 = V1 - v1;

    // Calculate current through R2
    i2 = v2 / R2;

    // Calculate voltage across R3
    v3 = v2 * (R3 / (R2 + R3));

    // Calculate current through R3
    i3 = v3 / R3;
}

// Simulate circuit
int main()
{
    // Calculate nodal voltages and currents for each time step
    for (int n = 0; n < N; n++)
    {
        calculate();

        // Print nodal voltages and currents
        printf("Time: %.3f, V1: %.2f, I1: %.2f, V2: %.2f, I2: %.2f, V3: %.2f, I3: %.2f\n", n * T, v1, i1, v2, i2, v3, i3);
    }

    return 0;
}