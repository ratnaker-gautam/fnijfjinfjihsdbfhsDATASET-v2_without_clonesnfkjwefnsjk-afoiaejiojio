//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_COMPONENTS 100
#define MAX_NAME_LENGTH 20

typedef enum {
    RESISTOR,
    CAPACITOR,
    INDUCTOR
} ComponentType;

typedef struct {
    char name[MAX_NAME_LENGTH];
    ComponentType type;
    double value; // ohms for resistors, farads for capacitors, henries for inductors
    int node1;    // node connections
    int node2;
} Component;

typedef struct {
    int nodeCount;
    int componentCount;
    Component components[MAX_COMPONENTS];
} Circuit;

void addComponent(Circuit *circuit, char *name, ComponentType type, double value, int node1, int node2) {
    if (circuit->componentCount < MAX_COMPONENTS) {
        Component *comp = &circuit->components[circuit->componentCount++];
        strncpy(comp->name, name, MAX_NAME_LENGTH);
        comp->type = type;
        comp->value = value;
        comp->node1 = node1;
        comp->node2 = node2;
    } else {
        printf("Error: Maximum number of components reached.\n");
    }
}

void printCircuit(const Circuit *circuit) {
    printf("Circuit contains %d components:\n", circuit->componentCount);
    for (int i = 0; i < circuit->componentCount; i++) {
        Component *comp = &circuit->components[i];
        char *typeStr = (comp->type == RESISTOR) ? "Resistor" : 
                        (comp->type == CAPACITOR) ? "Capacitor" : "Inductor";
        printf("  %s: %s (Value: %.2f) connected between nodes %d and %d\n",
               comp->name, typeStr, comp->value, comp->node1, comp->node2);
    }
}

double calculateTotalResistance(const Circuit *circuit) {
    double totalResistance = 0.0;
    for (int i = 0; i < circuit->componentCount; i++) {
        if (circuit->components[i].type == RESISTOR) {
            totalResistance += circuit->components[i].value;
        }
    }
    return totalResistance;
}

void simulateCircuit(const Circuit *circuit) {
    double totalResistance = calculateTotalResistance(circuit);
    if (totalResistance == 0.0) {
        printf("Total resistance is zero, check circuit configuration.\n");
        return;
    }
    
    printf("Simulating Circuit:\n");
    printf("  Total Resistance: %.2f Ohms\n", totalResistance);
    // Assuming a constant voltage source of 10V for simplicity
    double voltageSource = 10.0;
    double current = voltageSource / totalResistance;
    printf("  Current Flow: %.2f Amps\n", current);
}

int main() {
    Circuit circuit;
    circuit.nodeCount = 0;
    circuit.componentCount = 0;

    // Adding components
    addComponent(&circuit, "R1", RESISTOR, 100.0, 1, 2);
    addComponent(&circuit, "C1", CAPACITOR, 0.001, 2, 0);
    addComponent(&circuit, "L1", INDUCTOR, 0.01, 1, 0);
    addComponent(&circuit, "R2", RESISTOR, 200.0, 0, 3);
    
    printCircuit(&circuit);
    simulateCircuit(&circuit);
    
    return 0;
}