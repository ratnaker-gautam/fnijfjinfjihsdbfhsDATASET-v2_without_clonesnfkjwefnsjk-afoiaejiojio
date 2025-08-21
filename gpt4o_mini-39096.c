//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define the maximum number of components in a circuit
#define MAX_COMPONENTS 100

// Enumeration of component types
typedef enum {
    RESISTOR,
    CAPACITOR,
    INDUCTOR,
    UNKNOWN
} ComponentType;

// Structure to represent a circuit component
typedef struct {
    char name[20];
    ComponentType type;
    double value; // Value of the component (Ohms for resistor, Farads for capacitor, Henrys for inductor)
} Component;

// Structure to represent a circuit
typedef struct {
    Component components[MAX_COMPONENTS];
    int componentCount;
} Circuit;

// Function to create a new circuit
Circuit createCircuit() {
    Circuit circuit;
    circuit.componentCount = 0;
    return circuit;
}

// Function to add a component to the circuit
void addComponent(Circuit *circuit, const char *name, ComponentType type, double value) {
    if (circuit->componentCount < MAX_COMPONENTS) {
        strncpy(circuit->components[circuit->componentCount].name, name, sizeof(circuit->components[circuit->componentCount].name) - 1);
        circuit->components[circuit->componentCount].type = type;
        circuit->components[circuit->componentCount].value = value;
        circuit->componentCount++;
    } else {
        printf("Error: Maximum number of components reached.\n");
    }
}

// Function to calculate the total resistance in a series circuit
double calculateTotalResistance(Circuit *circuit) {
    double totalResistance = 0.0;
    for (int i = 0; i < circuit->componentCount; i++) {
        if (circuit->components[i].type == RESISTOR) {
            totalResistance += circuit->components[i].value;
        }
    }
    return totalResistance;
}

// Function to calculate total capacitance in parallel
double calculateTotalCapacitance(Circuit *circuit) {
    double totalCapacitance = 0.0;
    for (int i = 0; i < circuit->componentCount; i++) {
        if (circuit->components[i].type == CAPACITOR) {
            totalCapacitance += circuit->components[i].value;
        }
    }
    return totalCapacitance;
}

// Function to simulate the circuit
void simulateCircuit(Circuit *circuit) {
    double totalResistance = calculateTotalResistance(circuit);
    double totalCapacitance = calculateTotalCapacitance(circuit);

    printf("Circuit Simulation Results:\n");
    printf("---------------------------------\n");

    if (totalResistance > 0) {
        printf("Total Resistance (R): %.2f Ohms\n", totalResistance);
        printf("Total Current (I) at 10V: %.2f A\n", 10.0 / totalResistance);
    } else {
        printf("Circuit has no resistors or is open.\n");
    }

    if (totalCapacitance > 0) {
        printf("Total Capacitance (C): %.2f Farads\n", totalCapacitance);
        printf("Time Constant (τ) = R x C: %.2f seconds\n", totalResistance * totalCapacitance);
    } else {
        printf("Circuit has no capacitors.\n");
    }
}

int main() {
    Circuit myCircuit = createCircuit();

    // Adding components to the circuit
    addComponent(&myCircuit, "R1", RESISTOR, 1000.0); // 1k Ohm resistor
    addComponent(&myCircuit, "C1", CAPACITOR, 0.001); // 1 mF capacitor
    addComponent(&myCircuit, "R2", RESISTOR, 2000.0); // 2k Ohm resistor

    // Simulate circuit behavior
    simulateCircuit(&myCircuit);

    return 0;
}