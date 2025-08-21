//Falcon-180B DATASET v1.0 Category: Classical Circuit Simulator ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the circuit parameters
#define C 1e-6
#define R 1000
#define L 1e-3

// Define the time step for the simulation
#define DELTA_T 0.0001

// Define the total simulation time
#define TOTAL_TIME 0.1

// Define the number of time steps
#define NUM_STEPS (TOTAL_TIME / DELTA_T)

int main() {

    // Initialize the circuit variables
    double vc = 0.0; // Capacitor voltage
    double vr = 0.0; // Resistor voltage
    double il = 0.0; // Inductor current
    double vc_old = 0.0; // Old capacitor voltage
    double vr_old = 0.0; // Old resistor voltage
    double il_old = 0.0; // Old inductor current

    // Initialize the time step counter
    int t = 0;

    // Simulate the circuit for the specified time
    for (t = 0; t < NUM_STEPS; t++) {

        // Calculate the new capacitor voltage
        vc = vc_old + (R * il - vc_old - vr_old) / C * DELTA_T;

        // Calculate the new resistor voltage
        vr = vr_old + (vc - vr_old) / R * DELTA_T;

        // Calculate the new inductor current
        il = il_old + (vr - vr_old - L * il) / R * DELTA_T;

        // Save the old values for the next time step
        vc_old = vc;
        vr_old = vr;
        il_old = il;

        // Print the current values
        printf("Step %d: Vc = %.4f, Vr = %.4f, Il = %.4f\n", t, vc, vr, il);
    }

    return 0;
}