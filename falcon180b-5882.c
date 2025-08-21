//Falcon-180B DATASET v1.0 Category: Classical Circuit Simulator ; Style: ultraprecise
#include <stdio.h>
#include <math.h>

// Define the circuit components
#define R1 1000
#define R2 2000
#define R3 3000
#define C1 0.001
#define C2 0.005

// Define the time step for the simulation
#define DELTA_T 0.0001

// Define the number of time steps for the simulation
#define NUM_STEPS 10000

// Define the input voltage
#define VIN 5

// Define the initial conditions for the circuit components
double V1 = 0, V2 = 0, V3 = 0, I1 = 0, I2 = 0, I3 = 0;

// Define the function to calculate the circuit values
void calculateCircuitValues(double t) {
    // Calculate the voltage across R1
    double V1 = VIN - (I1 * R1);

    // Calculate the voltage across R2
    double V2 = V1 - (I1 * R2);

    // Calculate the voltage across R3
    double V3 = V2 - (I2 * R3);

    // Calculate the current through R1
    double I1 = (V1 - V2) / R1;

    // Calculate the current through R2
    double I2 = (V2 - V3) / R2;

    // Calculate the current through R3
    double I3 = (V3 - 0) / R3;
}

// Define the main function
int main() {
    // Initialize the circuit components
    V1 = VIN;
    V2 = 0;
    V3 = 0;
    I1 = 0;
    I2 = 0;
    I3 = 0;

    // Simulate the circuit for the specified number of time steps
    for (int i = 0; i < NUM_STEPS; i++) {
        // Calculate the circuit values at the current time step
        calculateCircuitValues(i * DELTA_T);

        // Print the circuit values at the current time step
        printf("Time: %f\n", i * DELTA_T);
        printf("V1: %f\n", V1);
        printf("V2: %f\n", V2);
        printf("V3: %f\n", V3);
        printf("I1: %f\n", I1);
        printf("I2: %f\n", I2);
        printf("I3: %f\n", I3);
    }

    // Return 0 to indicate successful program execution
    return 0;
}