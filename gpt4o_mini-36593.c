//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_COMPONENTS 50

typedef enum {
    RESISTOR,
    CAPACITOR,
    INDUCTOR,
    VOLTAGE_SOURCE,
    CURRENT_SOURCE
} ComponentType;

typedef struct {
    char name[20];
    ComponentType type;
    double value;  // Resistance in ohms, capacitance in farads, inductance in henrys, etc.
    double voltage; // For voltage and current sources
} Component;

typedef struct {
    Component components[MAX_COMPONENTS];
    int componentCount;
} Circuit;

void initCircuit(Circuit *circuit) {
    circuit->componentCount = 0;
}

void addComponent(Circuit *circuit, const char *name, ComponentType type, double value) {
    if (circuit->componentCount < MAX_COMPONENTS) {
        strcpy(circuit->components[circuit->componentCount].name, name);
        circuit->components[circuit->componentCount].type = type;
        circuit->components[circuit->componentCount].value = value;
        circuit->componentCount++;
    } else {
        printf("Circuit is full! Cannot add more components.\n");
    }
}

void printCircuit(const Circuit *circuit) {
    printf("Current Circuit Configuration:\n");
    for (int i = 0; i < circuit->componentCount; i++) {
        const Component *comp = &circuit->components[i];
        printf("Component %d: %s, Type: %d, Value: %.2f\n",
               i + 1, comp->name, comp->type, comp->value);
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

double calculateEquivalentCapacitance(const Circuit *circuit) {
    double totalCapacitance = 0.0;
    for (int i = 0; i < circuit->componentCount; i++) {
        if (circuit->components[i].type == CAPACITOR) {
            totalCapacitance += circuit->components[i].value;
        }
    }
    return 1 / totalCapacitance; // For capacitors in series
}

void simulateCircuit(const Circuit *circuit) {
    double totalResistance = calculateTotalResistance(circuit);
    double totalCapacitance = calculateEquivalentCapacitance(circuit);
    
    printf("Total Resistance in the circuit: %.2f Ohms\n", totalResistance);
    
    if (totalCapacitance != 0) {
        printf("Equivalent Capacitance in the circuit: %.2f Farads\n", totalCapacitance);
    } else {
        printf("No capacitors detected in the circuit.\n");
    }
}

int main() {
    Circuit myCircuit;
    initCircuit(&myCircuit);
    
    addComponent(&myCircuit, "R1", RESISTOR, 100);
    addComponent(&myCircuit, "C1", CAPACITOR, 0.001);
    addComponent(&myCircuit, "L1", INDUCTOR, 0.01);
    addComponent(&myCircuit, "V1", VOLTAGE_SOURCE, 5);
    addComponent(&myCircuit, "R2", RESISTOR, 200);
    
    printCircuit(&myCircuit);
    
    simulateCircuit(&myCircuit);
    
    return 0;
}