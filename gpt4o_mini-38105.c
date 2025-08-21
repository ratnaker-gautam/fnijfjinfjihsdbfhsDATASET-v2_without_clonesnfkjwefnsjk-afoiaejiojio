//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_COMPONENTS 100
#define MAX_NAME_LENGTH 20

typedef enum { RESISTOR, CAPACITOR, INDUCTOR, SOURCE } ComponentType;

typedef struct {
    char name[MAX_NAME_LENGTH];
    ComponentType type;
    float value; // ohms for resistor, farads for capacitor, henrys for inductor, volts for source
} Component;

typedef struct {
    Component components[MAX_COMPONENTS];
    int count;
} Circuit;

void initializeCircuit(Circuit *circuit) {
    circuit->count = 0;
}

int addComponent(Circuit *circuit, const char *name, ComponentType type, float value) {
    if (circuit->count >= MAX_COMPONENTS) {
        printf("Error: Cannot add more components, limit reached.\n");
        return -1;
    }
    strncpy(circuit->components[circuit->count].name, name, MAX_NAME_LENGTH);
    circuit->components[circuit->count].type = type;
    circuit->components[circuit->count].value = value;
    circuit->count++;
    return 0;
}

void displayCircuit(const Circuit *circuit) {
    printf("\nCircuit Components:\n");
    for (int i = 0; i < circuit->count; i++) {
        const char *typeString;
        switch (circuit->components[i].type) {
            case RESISTOR: typeString = "Resistor"; break;
            case CAPACITOR: typeString = "Capacitor"; break;
            case INDUCTOR: typeString = "Inductor"; break;
            case SOURCE: typeString = "Voltage Source"; break;
            default: typeString = "Unknown"; break;
        }
        printf("Name: %s, Type: %s, Value: %.2f\n", 
                circuit->components[i].name, typeString, circuit->components[i].value);
    }
}

float calculateTotalResistance(const Circuit *circuit) {
    float total = 0.0;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == RESISTOR) {
            total += circuit->components[i].value;
        }
    }
    return total;
}

float calculateTotalCapacitance(const Circuit *circuit) {
    float total = 0.0;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == CAPACITOR) {
            total += circuit->components[i].value;
        }
    }
    return total;
}

float calculateInductiveReactance(const Circuit *circuit, float frequency) {
    float total = 0.0;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == INDUCTOR) {
            total += 2 * M_PI * frequency * circuit->components[i].value;
        }
    }
    return total;
}

float calculateVoltageOutput(const Circuit *circuit) {
    float totalVoltage = 0.0;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == SOURCE) {
            totalVoltage += circuit->components[i].value;
        }
    }
    return totalVoltage;
}

int main() {
    Circuit myCircuit;
    initializeCircuit(&myCircuit);

    addComponent(&myCircuit, "R1", RESISTOR, 100.0);
    addComponent(&myCircuit, "C1", CAPACITOR, 0.01);
    addComponent(&myCircuit, "L1", INDUCTOR, 0.1);
    addComponent(&myCircuit, "V1", SOURCE, 5.0);

    displayCircuit(&myCircuit);

    float totalResistance = calculateTotalResistance(&myCircuit);
    printf("Total Resistance: %.2f Ohms\n", totalResistance);

    float totalCapacitance = calculateTotalCapacitance(&myCircuit);
    printf("Total Capacitance: %.2f F\n", totalCapacitance);

    float frequency = 50.0; // Frequency in Hz
    float totalInductiveReactance = calculateInductiveReactance(&myCircuit, frequency);
    printf("Total Inductive Reactance at %.2f Hz: %.2f Ohms\n", frequency, totalInductiveReactance);

    float totalVoltageOutput = calculateVoltageOutput(&myCircuit);
    printf("Total Voltage Output: %.2f Volts\n", totalVoltageOutput);

    return 0;
}