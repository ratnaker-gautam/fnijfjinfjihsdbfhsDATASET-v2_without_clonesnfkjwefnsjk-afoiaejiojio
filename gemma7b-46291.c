//Gemma-7B DATASET v1.0 Category: Classical Circuit Simulator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the circuit parameters
#define R1 5
#define R2 10
#define R3 20
#define C1 100
#define V1 10

// Define the time constants
#define T 0.001
#define Ts 10

// Define the nodal variables
double v1, v2, v3, i1, i2, i3;

// Main simulation loop
int main()
{
    // Initialize the variables
    v1 = V1;
    v2 = 0;
    v3 = 0;
    i1 = 0;
    i2 = 0;
    i3 = 0;

    // Simulate for the time constant
    for (int t = 0; t < Ts; t++)
    {
        // Calculate the nodal voltages and currents
        v2 = v1 * R1 / (R1 + R2);
        v3 = v2 * R2 / (R2 + R3);
        i1 = v1 / R1;
        i2 = v2 / R2;
        i3 = v3 / R3;

        // Update the variables
        v1 = v2;
        v2 = v3;

        // Delay for the next time step
        sleep(T);
    }

    // Print the final values
    printf("v1: %.2f V\n", v1);
    printf("v2: %.2f V\n", v2);
    printf("v3: %.2f V\n", v3);
    printf("i1: %.2f A\n", i1);
    printf("i2: %.2f A\n", i2);
    printf("i3: %.2f A\n", i3);

    return 0;
}