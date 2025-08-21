//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_COMPONENTS 10

typedef enum {
    RESISTOR,
    CAPACITOR,
    INDUCTOR,
    VOLTAGE_SOURCE,
    CURRENT_SOURCE
} ComponentType;

typedef struct {
    ComponentType type;
    char name[10];
    double value; // ohms for resistors, farads for capacitors, henrys for inductors, volts for sources, amps for current sources
} Component;

typedef struct {
    Component components[MAX_COMPONENTS];
    int count;
} Circuit;

// Function prototype declarations
void addComponent(Circuit* circuit, ComponentType type, const char* name, double value);
void displayCircuit(const Circuit* circuit);
double calculateTotalResistance(const Circuit* circuit);
double calculateTotalCapacitance(const Circuit* circuit);
double calculateTotalInductance(const Circuit* circuit);
double calculateTotalVoltage(const Circuit* circuit);
double calculateTotalCurrent(const Circuit* circuit);

int main() {
    Circuit circuit = {.count = 0};

    addComponent(&circuit, RESISTOR, "R1", 100);       // 100 ohms
    addComponent(&circuit, RESISTOR, "R2", 150);       // 150 ohms
    addComponent(&circuit, VOLTAGE_SOURCE, "V1", 12);  // 12 volts
    addComponent(&circuit, CAPACITOR, "C1", 0.001);    // 1 mF
    addComponent(&circuit, INDUCTOR, "L1", 0.1);       // 100 mH

    printf("Components in the circuit:\n");
    displayCircuit(&circuit);

    printf("\nTotal Resistance: %.2f ohms\n", calculateTotalResistance(&circuit));
    printf("Total Capacitance: %.6f F\n", calculateTotalCapacitance(&circuit));
    printf("Total Inductance: %.6f H\n", calculateTotalInductance(&circuit));
    printf("Total Voltage: %.2f V\n", calculateTotalVoltage(&circuit));
    printf("Total Current: %.2f A\n", calculateTotalCurrent(&circuit));

    return 0;
}

void addComponent(Circuit* circuit, ComponentType type, const char* name, double value) {
    if (circuit->count < MAX_COMPONENTS) {
        circuit->components[circuit->count].type = type;
        snprintf(circuit->components[circuit->count].name, sizeof(circuit->components[circuit->count].name), "%s", name);
        circuit->components[circuit->count].value = value;
        circuit->count++;
    } else {
        printf("Circuit is full! Cannot add more components.\n");
    }
}

void displayCircuit(const Circuit* circuit) {
    for (int i = 0; i < circuit->count; i++) {
        const Component* comp = &circuit->components[i];
        switch (comp->type) {
            case RESISTOR:
                printf("Component: %s (Resistor) Value: %.2f ohms\n", comp->name, comp->value);
                break;
            case CAPACITOR:
                printf("Component: %s (Capacitor) Value: %.6f F\n", comp->name, comp->value);
                break;
            case INDUCTOR:
                printf("Component: %s (Inductor) Value: %.6f H\n", comp->name, comp->value);
                break;
            case VOLTAGE_SOURCE:
                printf("Component: %s (Voltage Source) Value: %.2f V\n", comp->name, comp->value);
                break;
            case CURRENT_SOURCE:
                printf("Component: %s (Current Source) Value: %.2f A\n", comp->name, comp->value);
                break;
        }
    }
}

double calculateTotalResistance(const Circuit* circuit) {
    double total = 0;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == RESISTOR) {
            total += circuit->components[i].value;
        }
    }
    return total;
}

double calculateTotalCapacitance(const Circuit* circuit) {
    double total = 0;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == CAPACITOR) {
            total += circuit->components[i].value;
        }
    }
    return total;
}

double calculateTotalInductance(const Circuit* circuit) {
    double total = 0;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == INDUCTOR) {
            total += circuit->components[i].value;
        }
    }
    return total;
}

double calculateTotalVoltage(const Circuit* circuit) {
    double total = 0;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == VOLTAGE_SOURCE) {
            total += circuit->components[i].value;
        }
    }
    return total;
}

double calculateTotalCurrent(const Circuit* circuit) {
    double total = 0;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == CURRENT_SOURCE) {
            total += circuit->components[i].value;
        }
    }
    return total;
}