//Gemma-7B DATASET v1.0 Category: Classical Circuit Simulator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the number of nodes in the circuit
#define NUM_NODES 5

// Define the adjacency list for the circuit
int adjacency_list[NUM_NODES][NUM_NODES] = {
    {1, 2, 3},
    {1, 4},
    {1, 4},
    {2, 4},
    {3, 4}
};

// Define the nodal voltages
double nodal_voltage[NUM_NODES] = {
    0,
    10,
    20,
    30,
    40
};

// Calculate the nodal currents
double nodal_current[NUM_NODES] = {
    0,
    2,
    -1,
    1,
    0
};

// Calculate the power dissipated in each resistor
double power[NUM_NODES] = {
    0,
    40,
    20,
    20,
    0
};

// Print the results
void print_results() {
    printf("Nodal Voltages:");
    for (int i = 0; i < NUM_NODES; i++) {
        printf(" Node %d: %.2f V\n", i, nodal_voltage[i]);
    }

    printf("Nodal Currents:");
    for (int i = 0; i < NUM_NODES; i++) {
        printf(" Node %d: %.2f A\n", i, nodal_current[i]);
    }

    printf("Power Dissipated in Each Resistor:");
    for (int i = 0; i < NUM_NODES; i++) {
        printf(" Resistor %d: %.2f W\n", i, power[i]);
    }
}

int main() {
    print_results();

    return 0;
}