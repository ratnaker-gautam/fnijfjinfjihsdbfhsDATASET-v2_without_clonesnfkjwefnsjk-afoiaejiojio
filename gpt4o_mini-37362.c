//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMPONENTS 100
#define MAX_NAME_LENGTH 50

typedef enum { RESISTOR, CAPACITOR, INDUCTOR } ComponentType;

typedef struct {
    char name[MAX_NAME_LENGTH];
    ComponentType type;
    double value; // For resistor it's ohm, for capacitor it's farad, for inductor it's henry
} Component;

typedef struct {
    Component components[MAX_COMPONENTS];
    int componentCount;
} Circuit;

void initCircuit(Circuit *circuit) {
    circuit->componentCount = 0;
}

void addComponent(Circuit *circuit, const char *name, ComponentType type, double value) {
    if (circuit->componentCount >= MAX_COMPONENTS) {
        printf("Circuit is full, cannot add more components.\n");
        return;
    }
    strcpy(circuit->components[circuit->componentCount].name, name);
    circuit->components[circuit->componentCount].type = type;
    circuit->components[circuit->componentCount].value = value;
    circuit->componentCount++;
}

void displayComponents(const Circuit *circuit) {
    printf("Circuit Components:\n");
    for (int i = 0; i < circuit->componentCount; i++) {
        printf("Component %d: %s, Type: %d, Value: %.2f\n", i + 1,
               circuit->components[i].name, circuit->components[i].type,
               circuit->components[i].value);
    }
}

double calculateTotalResistance(const Circuit *circuit) {
    double totalRes = 0.0;
    for (int i = 0; i < circuit->componentCount; i++) {
        if (circuit->components[i].type == RESISTOR) {
            totalRes += circuit->components[i].value;
        }
    }
    return totalRes;
}

double calculateTotalCapacitance(const Circuit *circuit) {
    double totalCap = 0.0;
    for (int i = 0; i < circuit->componentCount; i++) {
        if (circuit->components[i].type == CAPACITOR) {
            totalCap += circuit->components[i].value;
        }
    }
    return totalCap;
}

double calculateTotalInductance(const Circuit *circuit) {
    double totalInd = 0.0;
    for (int i = 0; i < circuit->componentCount; i++) {
        if (circuit->components[i].type == INDUCTOR) {
            totalInd += circuit->components[i].value;
        }
    }
    return totalInd;
}

void simulateCircuit(const Circuit *circuit) {
    printf("\nSimulation Results:\n");
    double totalResistance = calculateTotalResistance(circuit);
    printf("Total Resistance: %.2f Ohms\n", totalResistance);
    
    double totalCapacitance = calculateTotalCapacitance(circuit);
    printf("Total Capacitance: %.2f Farads\n", totalCapacitance);
    
    double totalInductance = calculateTotalInductance(circuit);
    printf("Total Inductance: %.2f Henrys\n", totalInductance);
}

int main() {
    Circuit myCircuit;
    initCircuit(&myCircuit);
    
    addComponent(&myCircuit, "Resistor1", RESISTOR, 100.0);
    addComponent(&myCircuit, "Capacitor1", CAPACITOR, 0.001);
    addComponent(&myCircuit, "Inductor1", INDUCTOR, 0.01);
    addComponent(&myCircuit, "Resistor2", RESISTOR, 200.0);
    addComponent(&myCircuit, "Capacitor2", CAPACITOR, 0.002);
    
    displayComponents(&myCircuit);
    simulateCircuit(&myCircuit);
    
    return 0;
}