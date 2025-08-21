//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
    double value; // Ohms for resistor, Farads for capacitor, Henrys for inductor
} Component;

typedef struct {
    Component components[MAX_COMPONENTS];
    int count;
} Circuit;

void addComponent(Circuit *circuit, const char *name, ComponentType type, double value) {
    if (circuit->count < MAX_COMPONENTS) {
        strncpy(circuit->components[circuit->count].name, name, MAX_NAME_LENGTH - 1);
        circuit->components[circuit->count].name[MAX_NAME_LENGTH - 1] = '\0';
        circuit->components[circuit->count].type = type;
        circuit->components[circuit->count].value = value;
        circuit->count++;
    } else {
        printf("Circuit is full. Cannot add more components.\n");
    }
}

void displayComponents(const Circuit *circuit) {
    printf("Components in the circuit:\n");
    for (int i = 0; i < circuit->count; i++) {
        switch (circuit->components[i].type) {
            case RESISTOR:
                printf("Resistor: %s, Value: %.2f Ohms\n", circuit->components[i].name,
                       circuit->components[i].value);
                break;
            case CAPACITOR:
                printf("Capacitor: %s, Value: %.2f F\n", circuit->components[i].name,
                       circuit->components[i].value);
                break;
            case INDUCTOR:
                printf("Inductor: %s, Value: %.2f H\n", circuit->components[i].name,
                       circuit->components[i].value);
                break;
        }
    }
}

double calculateTotalResistance(const Circuit *circuit) {
    double totalResistance = 0.0;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == RESISTOR) {
            totalResistance += circuit->components[i].value;
        }
    }
    return totalResistance;
}

double calculateTotalCapacitance(const Circuit *circuit) {
    double totalCapacitance = 0.0;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == CAPACITOR) {
            totalCapacitance += circuit->components[i].value;
        }
    }
    return totalCapacitance;
}

double calculateTotalInductance(const Circuit *circuit) {
    double totalInductance = 0.0;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == INDUCTOR) {
            totalInductance += circuit->components[i].value;
        }
    }
    return totalInductance;
}

void simulateCircuit(const Circuit *circuit) {
    double totalResistance = calculateTotalResistance(circuit);
    double totalCapacitance = calculateTotalCapacitance(circuit);
    double totalInductance = calculateTotalInductance(circuit);
    
    printf("\nSimulation Results:\n");
    printf("Total Resistance: %.2f Ohms\n", totalResistance);
    printf("Total Capacitance: %.2f F\n", totalCapacitance);
    printf("Total Inductance: %.2f H\n", totalInductance);
}

int main() {
    Circuit myCircuit;
    myCircuit.count = 0;

    addComponent(&myCircuit, "R1", RESISTOR, 100.0);
    addComponent(&myCircuit, "C1", CAPACITOR, 0.001);
    addComponent(&myCircuit, "L1", INDUCTOR, 0.5);
    addComponent(&myCircuit, "R2", RESISTOR, 200.0);
    addComponent(&myCircuit, "C2", CAPACITOR, 0.002);

    displayComponents(&myCircuit);

    simulateCircuit(&myCircuit);

    return 0;
}