//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_COMPONENTS 100

typedef enum {
    RESISTOR,
    CAPACITOR,
    INDUCTOR,
    DC_SOURCE,
    AC_SOURCE
} ComponentType;

typedef struct {
    ComponentType type;
    char name[20];
    double value; // Resistance or capacitance in Ohms or Farads respectively
} Component;

typedef struct {
    Component components[MAX_COMPONENTS];
    int componentCount;
} Circuit;

void addComponent(Circuit *circuit, ComponentType type, const char *name, double value) {
    if (circuit->componentCount < MAX_COMPONENTS) {
        circuit->components[circuit->componentCount].type = type;
        strcpy(circuit->components[circuit->componentCount].name, name);
        circuit->components[circuit->componentCount].value = value;
        circuit->componentCount++;
    } else {
        printf("Max component limit reached!\n");
    }
}

void printCircuit(const Circuit *circuit) {
    printf("Circuit contains:\n");
    for (int i = 0; i < circuit->componentCount; ++i) {
        Component comp = circuit->components[i];
        switch(comp.type) {
            case RESISTOR:
                printf("Resistor: %s, Value: %.2f Ohms\n", comp.name, comp.value);
                break;
            case CAPACITOR:
                printf("Capacitor: %s, Value: %.2f F\n", comp.name, comp.value);
                break;
            case INDUCTOR:
                printf("Inductor: %s, Value: %.2f H\n", comp.name, comp.value);
                break;
            case DC_SOURCE:
                printf("DC Source: %s, Voltage: %.2f V\n", comp.name, comp.value);
                break;
            case AC_SOURCE:
                printf("AC Source: %s, Voltage: %.2f V (AC)\n", comp.name, comp.value);
                break;
        }
    }
}

double calculateTotalResistance(const Circuit *circuit) {
    double totalResistance = 0.0;
    for (int i = 0; i < circuit->componentCount; ++i) {
        if (circuit->components[i].type == RESISTOR) {
            totalResistance += circuit->components[i].value;
        }
    }
    return totalResistance;
}

double calculateTotalCapacitance(const Circuit *circuit) {
    double totalCapacitance = 0.0;
    for (int i = 0; i < circuit->componentCount; ++i) {
        if (circuit->components[i].type == CAPACITOR) {
            totalCapacitance += circuit->components[i].value;
        }
    }
    return totalCapacitance;
}

double calculateTotalInductance(const Circuit *circuit) {
    double totalInductance = 0.0;
    for (int i = 0; i < circuit->componentCount; ++i) {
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
    printf("Total Capacitance: %.10f F\n", totalCapacitance);
    printf("Total Inductance: %.10f H\n", totalInductance);
}

int main() {
    Circuit myCircuit;
    myCircuit.componentCount = 0;

    addComponent(&myCircuit, RESISTOR, "Resistor1", 100);
    addComponent(&myCircuit, CAPACITOR, "Capacitor1", 0.001);
    addComponent(&myCircuit, INDUCTOR, "Inductor1", 0.1);
    addComponent(&myCircuit, DC_SOURCE, "DC Source1", 12);
    addComponent(&myCircuit, AC_SOURCE, "AC Source1", 5);

    printCircuit(&myCircuit);
    simulateCircuit(&myCircuit);

    return 0;
}