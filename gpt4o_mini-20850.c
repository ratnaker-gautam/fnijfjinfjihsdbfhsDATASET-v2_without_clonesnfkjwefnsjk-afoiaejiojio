//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_COMPONENTS 100

typedef enum {
    RESISTOR,
    CAPACITOR,
    INDUCTOR,
    VOLTAGE_SOURCE,
    CURRENT_SOURCE
} ComponentType;

typedef struct {
    ComponentType type;
    double value; // The value of the component (R in ohms, C in farads, L in henries, V in volts, I in amperes)
} Component;

typedef struct {
    Component components[MAX_COMPONENTS];
    int count;
} Circuit;

void addComponent(Circuit *circuit, ComponentType type, double value) {
    if (circuit->count >= MAX_COMPONENTS) {
        printf("Error: Maximum components reached!\n");
        return;
    }
    circuit->components[circuit->count].type = type;
    circuit->components[circuit->count].value = value;
    circuit->count++;
}

void displayCircuit(Circuit *circuit) {
    printf("Circuit Components:\n");
    for (int i = 0; i < circuit->count; i++) {
        Component comp = circuit->components[i];
        switch (comp.type) {
            case RESISTOR:
                printf("R%d: %.2f Ohms\n", i + 1, comp.value);
                break;
            case CAPACITOR:
                printf("C%d: %.2f Farads\n", i + 1, comp.value);
                break;
            case INDUCTOR:
                printf("L%d: %.2f Henries\n", i + 1, comp.value);
                break;
            case VOLTAGE_SOURCE:
                printf("V%d: %.2f Volts\n", i + 1, comp.value);
                break;
            case CURRENT_SOURCE:
                printf("I%d: %.2f Amperes\n", i + 1, comp.value);
                break;
        }
    }
}

double calculateEquivalentResistance(Circuit *circuit) {
    double totalResistance = 0.0;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == RESISTOR) {
            totalResistance += circuit->components[i].value;
        }
    }
    return totalResistance;
}

double calculateTotalCapacitance(Circuit *circuit) {
    double totalCapacitance = 0.0;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == CAPACITOR) {
            totalCapacitance += circuit->components[i].value;
        }
    }
    return totalCapacitance;
}

double calculateTotalInductance(Circuit *circuit) {
    double totalInductance = 0.0;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == INDUCTOR) {
            totalInductance += circuit->components[i].value;
        }
    }
    return totalInductance;
}

int main() {
    Circuit myCircuit;
    myCircuit.count = 0;

    addComponent(&myCircuit, RESISTOR, 100.0);
    addComponent(&myCircuit, CAPACITOR, 0.01);
    addComponent(&myCircuit, INDUCTOR, 0.005);
    addComponent(&myCircuit, VOLTAGE_SOURCE, 5.0);
    addComponent(&myCircuit, CURRENT_SOURCE, 0.1);

    displayCircuit(&myCircuit);

    double equivalentResistance = calculateEquivalentResistance(&myCircuit);
    double totalCapacitance = calculateTotalCapacitance(&myCircuit);
    double totalInductance = calculateTotalInductance(&myCircuit);

    printf("Total Equivalent Resistance: %.2f Ohms\n", equivalentResistance);
    printf("Total Capacitance: %.5f Farads\n", totalCapacitance);
    printf("Total Inductance: %.5f Henries\n", totalInductance);

    return 0;
}