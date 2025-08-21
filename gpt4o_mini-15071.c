//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_COMPONENTS 100

typedef struct {
    char type[10]; // "resistor", "capacitor", "inductor"
    double value;  // Resistance in Ohms, Capacitance in Farads, Inductance in Henrys
    double voltage; // Voltage across the component
    double current; // Current through the component
} Component;

typedef struct {
    Component components[MAX_COMPONENTS];
    int componentCount;
} Circuit;

void initializeCircuit(Circuit *circuit) {
    circuit->componentCount = 0;
}

void addComponent(Circuit *circuit, const char *type, double value) {
    if (circuit->componentCount >= MAX_COMPONENTS) {
        printf("Maximum component limit reached.\n");
        return;
    }
    strcpy(circuit->components[circuit->componentCount].type, type);
    circuit->components[circuit->componentCount].value = value;
    circuit->components[circuit->componentCount].voltage = 0.0;
    circuit->components[circuit->componentCount].current = 0.0;
    circuit->componentCount++;
}

void calculateCurrent(Circuit *circuit, double inputVoltage) {
    for (int i = 0; i < circuit->componentCount; i++) {
        Component *comp = &circuit->components[i];

        if (strcmp(comp->type, "resistor") == 0) {
            comp->current = inputVoltage / comp->value;
            comp->voltage = inputVoltage;
        } else if (strcmp(comp->type, "capacitor") == 0) {
            comp->current = comp->value * (inputVoltage / (1.0 / (2 * M_PI * comp->value)));
            comp->voltage = inputVoltage;
        } else if (strcmp(comp->type, "inductor") == 0) {
            comp->current = inputVoltage / (2 * M_PI * comp->value);
            comp->voltage = inputVoltage;
        }
    }
}

void displayCircuit(Circuit *circuit) {
    printf("Circuit Components:\n");
    for (int i = 0; i < circuit->componentCount; i++) {
        Component *comp = &circuit->components[i];
        printf("Type: %s | Value: %.2f | Voltage: %.2f | Current: %.2f\n",
               comp->type, comp->value, comp->voltage, comp->current);
    }
}

int main() {
    Circuit circuit;
    initializeCircuit(&circuit);

    addComponent(&circuit, "resistor", 100.0);
    addComponent(&circuit, "capacitor", 0.000001);
    addComponent(&circuit, "inductor", 0.001);

    double inputVoltage;
    printf("Enter input voltage (V): ");
    scanf("%lf", &inputVoltage);

    calculateCurrent(&circuit, inputVoltage);
    displayCircuit(&circuit);

    return 0;
}