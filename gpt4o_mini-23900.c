//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_COMPONENTS 10

typedef enum {
    RESISTOR,
    CAPACITOR,
    INDUCTOR
} ComponentType;

typedef struct {
    ComponentType type;
    char name[20];
    double value; // In ohms for resistor, farads for capacitor, henrys for inductor
} Component;

typedef struct {
    Component components[MAX_COMPONENTS];
    int count;
} Circuit;

Circuit circuit;

void addComponent(ComponentType type, const char *name, double value) {
    if (circuit.count < MAX_COMPONENTS) {
        circuit.components[circuit.count].type = type;
        snprintf(circuit.components[circuit.count].name, sizeof(circuit.components[circuit.count].name), "%s", name);
        circuit.components[circuit.count].value = value;
        circuit.count++;
    } else {
        printf("Maximum component limit reached!\n");
    }
}

double calculateTotalResistance() {
    double totalResistance = 0.0;
    for (int i = 0; i < circuit.count; i++) {
        if (circuit.components[i].type == RESISTOR) {
            totalResistance += circuit.components[i].value;
        }
    }
    return totalResistance;
}

double calculateTotalCapacitance() {
    double totalCapacitance = 0.0;
    for (int i = 0; i < circuit.count; i++) {
        if (circuit.components[i].type == CAPACITOR) {
            totalCapacitance += circuit.components[i].value;
        }
    }
    return totalCapacitance;
}

double calculateTotalInductance() {
    double totalInductance = 0.0;
    for (int i = 0; i < circuit.count; i++) {
        if (circuit.components[i].type == INDUCTOR) {
            totalInductance += circuit.components[i].value;
        }
    }
    return totalInductance;
}

void displayCircuit() {
    printf("\nCurrent Circuit Configuration:\n");
    for (int i = 0; i < circuit.count; i++) {
        switch(circuit.components[i].type) {
            case RESISTOR:
                printf("Resistor: %s, Value: %.2f Ohms\n", 
                        circuit.components[i].name, circuit.components[i].value);
                break;
            case CAPACITOR:
                printf("Capacitor: %s, Value: %.2f Farads\n", 
                        circuit.components[i].name, circuit.components[i].value);
                break;
            case INDUCTOR:
                printf("Inductor: %s, Value: %.2f Henries\n", 
                        circuit.components[i].name, circuit.components[i].value);
                break;
        }
    }
}

void simulateCircuit() {
    double totalResistance = calculateTotalResistance();
    double totalCapacitance = calculateTotalCapacitance();
    double totalInductance = calculateTotalInductance();

    printf("\nSimulation Results:\n");
    printf("Total Resistance: %.2f Ohms\n", totalResistance);
    printf("Total Capacitance: %.2f Farads\n", totalCapacitance);
    printf("Total Inductance: %.2f Henries\n", totalInductance);
}

int main() {
    circuit.count = 0;

    addComponent(RESISTOR, "R1", 100.0);
    addComponent(CAPACITOR, "C1", 0.00001);
    addComponent(INDUCTOR, "L1", 0.1);

    displayCircuit();
    simulateCircuit();

    return 0;
}