//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_COMPONENTS 100

typedef struct {
    char name[20];
    double value; // In Ohms for resistors, Farads for capacitors, Henrys for inductors
} Component;

typedef struct {
    Component components[MAX_COMPONENTS];
    int count;
} Circuit;

// Function to initialize the circuit
void initCircuit(Circuit* circuit) {
    circuit->count = 0;
}

// Function to add a component to the circuit
int addComponent(Circuit* circuit, const char* name, double value) {
    if (circuit->count < MAX_COMPONENTS) {
        strcpy(circuit->components[circuit->count].name, name);
        circuit->components[circuit->count].value = value;
        circuit->count++;
        return 1; // Successfully added
    }
    return 0; // Failed to add
}

// Function to remove a component from the circuit
int removeComponent(Circuit* circuit, const char* name) {
    for (int i = 0; i < circuit->count; i++) {
        if (strcmp(circuit->components[i].name, name) == 0) {
            for (int j = i; j < circuit->count - 1; j++) {
                circuit->components[j] = circuit->components[j + 1];
            }
            circuit->count--;
            return 1; // Successfully removed
        }
    }
    return 0; // Not found
}

// Function to calculate total resistance in series
double calculateTotalResistance(Circuit* circuit) {
    double total = 0;
    for (int i = 0; i < circuit->count; i++) {
        total += circuit->components[i].value;
    }
    return total;
}

// Function to calculate capacitance in parallel
double calculateTotalCapacitance(Circuit* circuit) {
    double total = 0;
    for (int i = 0; i < circuit->count; i++) {
        total += 1 / circuit->components[i].value;
    }
    return (total == 0) ? 0 : 1 / total;
}

// Function to display the circuit components
void displayComponents(Circuit* circuit) {
    printf("Circuit Components:\n");
    for (int i = 0; i < circuit->count; i++) {
        printf("Name: %s, Value: %.2f\n", circuit->components[i].name, circuit->components[i].value);
    }
}

// Main function
int main() {
    Circuit circuit;
    initCircuit(&circuit);

    // Adding components to the circuit
    addComponent(&circuit, "R1", 100);     // 100 Ohm Resistor
    addComponent(&circuit, "R2", 200);     // 200 Ohm Resistor
    addComponent(&circuit, "C1", 0.001);   // 1000 μF Capacitor
    addComponent(&circuit, "L1", 0.01);    // 10 mH Inductor

    displayComponents(&circuit);

    // Calculating Total Resistance in Series
    double totalResistance = calculateTotalResistance(&circuit);
    printf("Total Resistance (Series): %.2f Ohms\n", totalResistance);

    // Calculating Total Capacitance in Parallel
    double totalCapacitance = calculateTotalCapacitance(&circuit);
    printf("Total Capacitance (Parallel): %.2f F\n", totalCapacitance);

    // Removing a component
    removeComponent(&circuit, "R1");
    printf("\nAfter removing R1:\n");
    displayComponents(&circuit);

    // Re-calculating Total Resistance
    totalResistance = calculateTotalResistance(&circuit);
    printf("Total Resistance (Series): %.2f Ohms\n", totalResistance);

    return 0;
}