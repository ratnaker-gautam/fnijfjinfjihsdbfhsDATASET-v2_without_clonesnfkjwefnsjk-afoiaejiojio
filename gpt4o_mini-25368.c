//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_COMPONENTS 100
#define MAX_NAME_LENGTH 50

typedef enum { RESISTOR, CAPACITOR, INDUCTOR } ComponentType;

typedef struct {
    char name[MAX_NAME_LENGTH];
    ComponentType type;
    double value; // Ohms for resistors, Farads for capacitors, Henries for inductors
} Component;

typedef struct {
    Component components[MAX_COMPONENTS];
    int count;
} Circuit;

void addComponent(Circuit *circuit, const char *name, ComponentType type, double value) {
    if (circuit->count < MAX_COMPONENTS) {
        strncpy(circuit->components[circuit->count].name, name, MAX_NAME_LENGTH);
        circuit->components[circuit->count].type = type;
        circuit->components[circuit->count].value = value;
        circuit->count++;
    } else {
        printf("Cannot add more components, circuit limit reached!\n");
    }
}

void printCircuit(const Circuit *circuit) {
    printf("Circuit Components:\n");
    for (int i = 0; i < circuit->count; i++) {
        const Component *comp = &circuit->components[i];
        const char *typeStr = (comp->type == RESISTOR) ? "Resistor" :
                              (comp->type == CAPACITOR) ? "Capacitor" : "Inductor";
        printf(" %s: %s with value %.2f\n", comp->name, typeStr, comp->value);
    }
    printf("Total Components: %d\n", circuit->count);
}

double calculateTotalResistance(const Circuit *circuit) {
    double totalResistance = 0;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == RESISTOR) {
            totalResistance += circuit->components[i].value;
        }
    }
    return totalResistance;
}

double calculateTotalCapacitance(const Circuit *circuit) {
    double totalCapacitance = 0;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == CAPACITOR) {
            totalCapacitance += circuit->components[i].value;
        }
    }
    return totalCapacitance;
}

double calculateTotalInductance(const Circuit *circuit) {
    double totalInductance = 0;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == INDUCTOR) {
            totalInductance += circuit->components[i].value;
        }
    }
    return totalInductance;
}

void simulateCircuit(const Circuit *circuit) {
    printf("Circuit Simulation Results:\n");
    double totalResistance = calculateTotalResistance(circuit);
    double totalCapacitance = calculateTotalCapacitance(circuit);
    double totalInductance = calculateTotalInductance(circuit);

    printf("Total Resistance: %.2f Ohms\n", totalResistance);
    printf("Total Capacitance: %.2f F\n", totalCapacitance);
    printf("Total Inductance: %.2f H\n", totalInductance);

    double impedanceMagnitude = sqrt(totalResistance * totalResistance + 
                                      pow(1 / (2 * M_PI * 60 * totalCapacitance), 2) + 
                                      pow(2 * M_PI * 60 * totalInductance, 2));
    printf("Impedance Magnitude at 60Hz: %.2f Ohms\n", impedanceMagnitude);
}

int main() {
    Circuit circuit = { .count = 0 };

    addComponent(&circuit, "R1", RESISTOR, 100); // 100 Ohms
    addComponent(&circuit, "C1", CAPACITOR, 0.01); // 10 mF
    addComponent(&circuit, "L1", INDUCTOR, 0.1); // 100 mH

    printCircuit(&circuit);
    simulateCircuit(&circuit);

    return 0;
}