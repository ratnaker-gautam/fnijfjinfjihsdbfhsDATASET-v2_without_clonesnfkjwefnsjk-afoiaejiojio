//Falcon-180B DATASET v1.0 Category: Classical Circuit Simulator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the circuit parameters
#define NODES 4
#define INITIAL_VOLTAGE 5.0
#define RESISTANCE 100.0
#define CAPACITANCE 0.1
#define TIME_STEP 0.01

// Define the circuit nodes
struct node {
    double voltage;
    double current;
};

// Define the circuit
struct node circuit[NODES];

// Initialize the circuit
void init_circuit() {
    for (int i = 0; i < NODES; i++) {
        circuit[i].voltage = INITIAL_VOLTAGE;
        circuit[i].current = 0.0;
    }
}

// Calculate the current through a capacitor
double calculate_current(double voltage) {
    return (voltage / RESISTANCE) * CAPACITANCE;
}

// Calculate the voltage across a capacitor
double calculate_voltage(double current) {
    return current * RESISTANCE * CAPACITANCE;
}

// Simulate the circuit for a given time step
void simulate_circuit(double time_step) {
    for (int i = 0; i < NODES; i++) {
        if (i == 0) {
            circuit[i].voltage += time_step * calculate_current(circuit[i].voltage);
        } else {
            circuit[i].voltage += time_step * calculate_voltage(circuit[i].voltage - circuit[i-1].voltage);
        }
    }
}

// Print the circuit parameters
void print_circuit() {
    for (int i = 0; i < NODES; i++) {
        printf("Node %d: Voltage = %.2fV, Current = %.2fA\n", i+1, circuit[i].voltage, calculate_current(circuit[i].voltage));
    }
}

// Main function
int main() {
    init_circuit();
    for (double time = 0.0; time < 1.0; time += TIME_STEP) {
        simulate_circuit(TIME_STEP);
        print_circuit();
    }
    return 0;
}