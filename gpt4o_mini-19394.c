//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_COMPONENTS 50

typedef enum { RESISTOR, CAPACITOR, INDUCTOR } ComponentType;

typedef struct {
    ComponentType type;
    char name[10];
    double value;  // In ohms for resistors, farads for capacitors, henries for inductors
    double voltage; // Voltage across the component, initialized to 0
    double current; // Current through the component, initialized to 0
} Component;

typedef struct {
    Component components[MAX_COMPONENTS];
    int count;
} Circuit;

void initializeCircuit(Circuit *circuit) {
    circuit->count = 0;
}

void addComponent(Circuit *circuit, ComponentType type, const char *name, double value) {
    if (circuit->count >= MAX_COMPONENTS) {
        printf("Error: Maximum number of components reached.\n");
        return;
    }
    Component *comp = &circuit->components[circuit->count++];
    comp->type = type;
    strncpy(comp->name, name, sizeof(comp->name) - 1);
    comp->value = value;
    comp->voltage = 0;
    comp->current = 0;
}

void calculateCircuit(Circuit *circuit) {
    double totalResistance = 0;
    double totalCapacitance = 0;
    double totalInductance = 0;

    for (int i = 0; i < circuit->count; i++) {
        Component *comp = &circuit->components[i];
        switch (comp->type) {
            case RESISTOR:
                totalResistance += comp->value;
                break;
            case CAPACITOR:
                totalCapacitance += comp->value;
                break;
            case INDUCTOR:
                totalInductance += comp->value;
                break;
        }
    }

    printf("\nCircuit Analysis:\n");
    printf("Total Resistance: %.2f ohms\n", totalResistance);
    printf("Total Capacitance: %.2f farads\n", totalCapacitance);
    printf("Total Inductance: %.2f henries\n", totalInductance);

    // Let's assume a simple DC circuit and calculate total current for one resistor
    double sourceVoltage = 5.0; // voltage of the source
    if (totalResistance != 0) {
        double current = sourceVoltage / totalResistance;
        printf("Total current (I = V/R): %.2f A\n", current);
        // Update each component current
        for (int i = 0; i < circuit->count; i++) {
            if (circuit->components[i].type == RESISTOR) {
                circuit->components[i].current = current; // All resistors in series share the same current
                circuit->components[i].voltage = current * circuit->components[i].value; // V = IR
            }
        }
    } else {
        printf("Circuit is open (no total resistance).\n");
    }
}

void displayCircuit(Circuit *circuit) {
    printf("\nCurrent Circuit Components:\n");
    for (int i = 0; i < circuit->count; i++) {
        Component *comp = &circuit->components[i];
        printf("Component: %s, Type: %s, Value: %.2f, Voltage: %.2f, Current: %.2f\n",
               comp->name,
               (comp->type == RESISTOR) ? "Resistor" :
               (comp->type == CAPACITOR) ? "Capacitor" : "Inductor",
               comp->value, comp->voltage, comp->current);
    }
}

int main() {
    Circuit circuit;
    initializeCircuit(&circuit);

    // Adding components
    addComponent(&circuit, RESISTOR, "R1", 100.0); // 100 ohm resistor
    addComponent(&circuit, CAPACITOR, "C1", 0.01); // 10 mF capacitor
    addComponent(&circuit, INDUCTOR, "L1", 0.1); // 0.1 H inductor
    addComponent(&circuit, RESISTOR, "R2", 200.0); // 200 ohm resistor

    // Calculate circuit values
    calculateCircuit(&circuit);

    // Display all components
    displayCircuit(&circuit);

    // Cleanup if necessary (not in this simple case)
    return 0;
}