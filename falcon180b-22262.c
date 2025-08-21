//Falcon-180B DATASET v1.0 Category: Classical Circuit Simulator ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the circuit components
#define R 100
#define C 1e-6
#define L 1e-3
#define V_SOURCE 5
#define I_SOURCE 2

// Define the time step
#define TIME_STEP 1e-6

// Define the number of time steps
#define NUM_STEPS 1000

// Define the node voltages
double V1, V2;

// Define the node currents
double I1, I2;

// Define the time
double t;

// Define the time step size
double dt;

// Define the circuit topology
int topology[2] = {1, 2};

// Define the circuit parameters
double params[3] = {R, C, L};

// Define the source values
double sources[2] = {V_SOURCE, I_SOURCE};

void init() {
    // Initialize the node voltages
    V1 = 0;
    V2 = 0;

    // Initialize the node currents
    I1 = 0;
    I2 = 0;

    // Initialize the time
    t = 0;

    // Initialize the time step size
    dt = TIME_STEP;
}

void update() {
    // Update the node voltages
    V1 += dt * (sources[0] - (params[0] * I1 + params[1] * I2));
    V2 += dt * (sources[1] - (params[1] * I1 - params[0] * I2));

    // Update the node currents
    I1 += dt * (params[0] * V1 - params[1] * V2);
    I2 += dt * (params[1] * V1 + params[0] * V2);

    // Update the time
    t += dt;
}

void print_results() {
    // Print the node voltages
    printf("Node 1 voltage: %e\n", V1);
    printf("Node 2 voltage: %e\n", V2);

    // Print the node currents
    printf("Node 1 current: %e\n", I1);
    printf("Node 2 current: %e\n", I2);
}

int main() {
    // Initialize the circuit
    init();

    // Simulate the circuit
    for (int i = 0; i < NUM_STEPS; i++) {
        update();
    }

    // Print the results
    print_results();

    return 0;
}