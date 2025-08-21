//Gemma-7B DATASET v1.0 Category: Classical Circuit Simulator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the circuit parameters
#define R1 100
#define R2 220
#define C1 0.01
#define V1 5

// Define the time constants
#define T 0.001
#define MAX_TIME 1000

// Declare the circuit variables
double voltage, current, charge, time, elapsed_time;

void simulate()
{
    // Calculate the time-dependent voltage across the capacitor
    voltage = V1 * (1 - exp(-time / (R1 * C1)));

    // Calculate the current flowing through the circuit
    current = voltage / R2;

    // Calculate the charge stored on the capacitor
    charge = C1 * voltage;

    // Update the elapsed time
    elapsed_time += T;
}

int main()
{
    // Initialize the variables
    time = 0;
    elapsed_time = 0;

    // Simulate the circuit for the maximum time
    for (int i = 0; i < MAX_TIME; i++)
    {
        simulate();

        // Print the voltage, current, and charge at each time step
        printf("Time: %.3f, Voltage: %.2f, Current: %.2f, Charge: %.2f\n", time, voltage, current, charge);

        // Increment the time
        time += T;
    }

    return 0;
}