//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_COMPONENTS 100

typedef enum { RESISTOR, CAPACITOR, INDUCTOR } ComponentType;

typedef struct {
    ComponentType type;
    char name[16];
    double value; // ohms for resistor, farads for capacitor, henries for inductor
    double voltage;
    double current;
} Component;

typedef struct {
    Component components[MAX_COMPONENTS];
    int count;
} Circuit;

void addComponent(Circuit* circuit, ComponentType type, const char* name, double value) {
    if (circuit->count < MAX_COMPONENTS) {
        circuit->components[circuit->count].type = type;
        snprintf(circuit->components[circuit->count].name, sizeof(circuit->components[circuit->count].name), "%s", name);
        circuit->components[circuit->count].value = value;
        circuit->components[circuit->count].voltage = 0;
        circuit->components[circuit->count].current = 0;
        circuit->count++;
    } else {
        printf("Circuit is full, cannot add more components.\n");
    }
}

void calculateVoltages(Circuit* circuit) {
    for (int i = 0; i < circuit->count; ++i) {
        Component* c = &circuit->components[i];
        switch (c->type) {
            case RESISTOR:
                c->voltage = c->current * c->value;  // Ohm's law
                break;
            case CAPACITOR:
                c->voltage = c->current / c->value;  // V = Q/C, assuming current is charge flow over time
                break;
            case INDUCTOR:
                c->voltage = c->value * c->current;  // V = L * di/dt, simplified for static
                break;
        }
    }
}

void displayCircuit(Circuit* circuit) {
    printf("Circuit:\n");
    for (int i = 0; i < circuit->count; i++) {
        Component* c = &circuit->components[i];
        const char* typeStr = (c->type == RESISTOR) ? "Resistor" : (c->type == CAPACITOR) ? "Capacitor" : "Inductor";
        printf("%s: %s, Value: %.2f, Voltage: %.2f, Current: %.2f\n",
               typeStr, c->name, c->value, c->voltage, c->current);
    }
}

int main() {
    Circuit circuit = { .count = 0 };

    addComponent(&circuit, RESISTOR, "R1", 100.0);
    addComponent(&circuit, CAPACITOR, "C1", 0.001);
    addComponent(&circuit, INDUCTOR, "L1", 0.5);
    
    // Assign example currents for demonstration
    circuit.components[0].current = 0.1; // R1
    circuit.components[1].current = 0.2; // C1
    circuit.components[2].current = 0.05; // L1

    calculateVoltages(&circuit);
    displayCircuit(&circuit);

    return 0;
}