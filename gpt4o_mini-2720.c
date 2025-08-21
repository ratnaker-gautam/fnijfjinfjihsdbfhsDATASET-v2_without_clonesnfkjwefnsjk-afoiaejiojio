//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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
    char name[20];
    double value; // Ohms for resistors, Farads for capacitors, Henrys for inductors, Volts for voltage sources, Amps for current sources
} Component;

typedef struct {
    Component components[MAX_COMPONENTS];
    int count;
} Circuit;

void initCircuit(Circuit *circuit) {
    circuit->count = 0;
}

void addComponent(Circuit *circuit, ComponentType type, const char *name, double value) {
    if (circuit->count < MAX_COMPONENTS) {
        Component newComponent;
        newComponent.type = type;
        strncpy(newComponent.name, name, sizeof(newComponent.name) - 1);
        newComponent.name[sizeof(newComponent.name) - 1] = '\0';
        newComponent.value = value;
        circuit->components[circuit->count++] = newComponent;
    } else {
        printf("Circuit is full, cannot add more components.\n");
    }
}

void printCircuit(const Circuit *circuit) {
    printf("Circuit Components:\n");
    for (int i = 0; i < circuit->count; i++) {
        Component comp = circuit->components[i];
        printf("Component %d: Name: %s, Type: ", i + 1, comp.name);
        switch (comp.type) {
            case RESISTOR: printf("Resistor, Value: %.2f Ohms\n", comp.value); break;
            case CAPACITOR: printf("Capacitor, Value: %.2f Farads\n", comp.value); break;
            case INDUCTOR: printf("Inductor, Value: %.2f Henrys\n", comp.value); break;
            case VOLTAGE_SOURCE: printf("Voltage Source, Value: %.2f Volts\n", comp.value); break;
            case CURRENT_SOURCE: printf("Current Source, Value: %.2f Amps\n", comp.value); break;
        }
    }
}

void simulateCircuit(const Circuit *circuit) {
    printf("\nSimulating Circuit...\n");
    double totalResistance = 0;
    double totalCapacitance = 0;
    
    for (int i = 0; i < circuit->count; i++) {
        Component comp = circuit->components[i];
        if (comp.type == RESISTOR) {
            totalResistance += comp.value;
        } else if (comp.type == CAPACITOR) {
            totalCapacitance += comp.value;
        }
    }

    printf("Total Resistance: %.2f Ohms\n", totalResistance);
    printf("Total Capacitance: %.2f Farads\n", totalCapacitance);
}

void clearCircuit(Circuit *circuit) {
    circuit->count = 0;
}

int main() {
    Circuit circuit;
    initCircuit(&circuit);

    addComponent(&circuit, RESISTOR, "R1", 100.0);
    addComponent(&circuit, RESISTOR, "R2", 220.0);
    addComponent(&circuit, CAPACITOR, "C1", 0.000001);
    addComponent(&circuit, VOLTAGE_SOURCE, "V1", 12.0);
    addComponent(&circuit, INDUCTOR, "L1", 0.1);

    printCircuit(&circuit);
    
    simulateCircuit(&circuit);
    
    clearCircuit(&circuit);
    printf("Circuit cleared.\n");
    
    // Adding new components to demonstrate clear function
    addComponent(&circuit, CURRENT_SOURCE, "I1", 0.5);
    printCircuit(&circuit);

    return 0;
}