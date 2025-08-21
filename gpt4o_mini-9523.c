//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMPONENTS 100
#define MAX_NODES 10

typedef enum {
    RESISTOR,
    CAPACITOR,
    INDUCTOR,
    VOLTAGE_SOURCE,
    CURRENT_SOURCE
} ComponentType;

typedef struct {
    ComponentType type;
    char name[10];
    double value; // resistance, capacitance, etc.
    int node1;
    int node2;
} Component;

typedef struct {
    int numNodes;
    Component components[MAX_COMPONENTS];
    int numComponents;
} Circuit;

Circuit circuit;

void addComponent(ComponentType type, const char* name, double value, int node1, int node2) {
    if (circuit.numComponents >= MAX_COMPONENTS) {
        printf("Error: Maximum number of components reached.\n");
        return;
    }
    Component newComponent;
    newComponent.type = type;
    strncpy(newComponent.name, name, sizeof(newComponent.name) - 1);
    newComponent.name[sizeof(newComponent.name) - 1] = '\0'; // ensure null-terminated
    newComponent.value = value;
    newComponent.node1 = node1;
    newComponent.node2 = node2;

    circuit.components[circuit.numComponents++] = newComponent;
}

void printCircuit() {
    printf("Circuit:\n");
    for (int i = 0; i < circuit.numComponents; i++) {
        Component comp = circuit.components[i];
        const char* typeStr;

        switch (comp.type) {
            case RESISTOR: typeStr = "Resistor"; break;
            case CAPACITOR: typeStr = "Capacitor"; break;
            case INDUCTOR: typeStr = "Inductor"; break;
            case VOLTAGE_SOURCE: typeStr = "Voltage Source"; break;
            case CURRENT_SOURCE: typeStr = "Current Source"; break;
            default: typeStr = "Unknown"; break;
        }
        printf("%s %s: %f between Node %d and Node %d\n", 
                typeStr, comp.name, comp.value, comp.node1, comp.node2);
    }
}

double calculateEquivalentResistance() {
    double req = 0.0;
    for (int i = 0; i < circuit.numComponents; i++) {
        if (circuit.components[i].type == RESISTOR) {
            req += 1 / circuit.components[i].value;
        }
    }
    return req > 0 ? 1 / req : 0; // return 0 if no resistors
}

void simulateCircuit() {
    printf("Simulating Circuit...\n");
    double req = calculateEquivalentResistance();
    if (req > 0) {
        printf("Equivalent Resistance: %f Ohms\n", req);
    } else {
        printf("No resistors present in the circuit.\n");
    }
}

void clearCircuit() {
    circuit.numComponents = 0;
}

int main() {
    circuit.numComponents = 0;

    // Adding components
    addComponent(RESISTOR, "R1", 1000.0, 1, 2); // R1 = 1k Ohm
    addComponent(RESISTOR, "R2", 2000.0, 2, 3); // R2 = 2k Ohm
    addComponent(VOLTAGE_SOURCE, "V1", 5.0, 1, 0); // V1 = 5V
    addComponent(CAPACITOR, "C1", 1e-6, 3, 0); // C1 = 1uF
    addComponent(CURRENT_SOURCE, "I1", 0.01, 2, 0); // I1 = 10mA

    // Print the circuit
    printCircuit();

    // Simulate the circuit
    simulateCircuit();

    // Clear the circuit for re-use
    clearCircuit();

    return 0;
}