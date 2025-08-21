//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMPONENTS 100
#define MAX_NAME_LENGTH 50

typedef enum { RESISTOR, CAPACITOR, INDUCTOR, VOLTAGE_SOURCE } ComponentType;

typedef struct {
    char name[MAX_NAME_LENGTH];
    ComponentType type;
    float value; // Value in Ohms for resistors, Farads for capacitors, Henrys for inductors, Volts for voltage sources
} Component;

typedef struct {
    Component components[MAX_COMPONENTS];
    int count;
} Circuit;

void initializeCircuit(Circuit* circuit) {
    circuit->count = 0;
}

void addComponent(Circuit* circuit, const char* name, ComponentType type, float value) {
    if (circuit->count >= MAX_COMPONENTS) {
        printf("Circuit can hold a maximum of %d components.\n", MAX_COMPONENTS);
        return;
    }
    strncpy(circuit->components[circuit->count].name, name, MAX_NAME_LENGTH - 1);
    circuit->components[circuit->count].name[MAX_NAME_LENGTH - 1] = '\0';
    circuit->components[circuit->count].type = type;
    circuit->components[circuit->count].value = value;
    circuit->count++;
}

void displayCircuit(const Circuit* circuit) {
    printf("Circuit Components:\n");
    for (int i = 0; i < circuit->count; i++) {
        const Component* comp = &circuit->components[i];
        const char* typeNames[] = { "Resistor", "Capacitor", "Inductor", "Voltage Source" };
        printf(" %d: %s - %s (%f)\n", i + 1, comp->name, typeNames[comp->type], comp->value);
    }
}

float simulateCircuit(const Circuit* circuit) {
    float totalResistance = 0.0f;
    float totalVoltage = 0.0f;
    for (int i = 0; i < circuit->count; i++) {
        const Component* comp = &circuit->components[i];
        switch (comp->type) {
            case RESISTOR:
                totalResistance += comp->value;
                break;
            case VOLTAGE_SOURCE:
                totalVoltage += comp->value;
                break;
            // Ignoring capacitors and inductors for this simple simulation
            default:
                break;
        }
    }
    if (totalResistance > 0) {
        float current = totalVoltage / totalResistance;
        printf("Total Voltage: %.2f V\n", totalVoltage);
        printf("Total Resistance: %.2f Ohm\n", totalResistance);
        printf("Calculated Current: %.2f A\n", current);
        return current;
    } else {
        printf("Cannot calculate current with zero resistance.\n");
        return 0;
    }
}

int main() {
    Circuit circuit;
    initializeCircuit(&circuit);

    addComponent(&circuit, "R1", RESISTOR, 100.0); // 100 Ohm Resistor
    addComponent(&circuit, "R2", RESISTOR, 200.0); // 200 Ohm Resistor
    addComponent(&circuit, "V1", VOLTAGE_SOURCE, 12.0); // 12V Voltage Source
    addComponent(&circuit, "C1", CAPACITOR, 0.1); // 0.1 F Capacitor (not used in current calc)
    addComponent(&circuit, "L1", INDUCTOR, 0.01); // 0.01 H Inductor (not used in current calc)

    displayCircuit(&circuit);
    simulateCircuit(&circuit);

    return 0;
}