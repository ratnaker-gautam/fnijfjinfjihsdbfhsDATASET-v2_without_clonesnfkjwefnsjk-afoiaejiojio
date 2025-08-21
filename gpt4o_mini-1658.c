//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_COMPONENTS 100

typedef enum { RESISTOR, CAPACITOR, INDUCTOR, SOURCE } ComponentType;

typedef struct {
    ComponentType type;
    char name[20];
    double value; // For resistors - ohms; for capacitors - farads; for inductors - henries
    double voltage; // for sources
    double current; // Calculated current through each component
} Component;

typedef struct {
    Component components[MAX_COMPONENTS];
    int count;
} Circuit;

void addComponent(Circuit* circuit, ComponentType type, const char* name, double value) {
    if (circuit->count >= MAX_COMPONENTS) {
        printf("Cannot add more components to the circuit.\n");
        return;
    }
    Component* comp = &circuit->components[circuit->count++];
    comp->type = type;
    snprintf(comp->name, sizeof(comp->name), "%s", name);
    comp->value = value;
    comp->voltage = 0.0;
    comp->current = 0.0;
}

void simulateCircuit(Circuit* circuit) {
    printf("Simulating Circuit:\n");
    for (int i = 0; i < circuit->count; i++) {
        Component* comp = &circuit->components[i];
        switch (comp->type) {
            case RESISTOR:
                printf("Component: Resistor: %s, Value: %.2f Ohms\n", comp->name, comp->value);
                // Assume voltage across resistor is 10V
                comp->voltage = 10.0;
                comp->current = comp->voltage / comp->value;
                printf("Current through %s: %.2f A\n", comp->name, comp->current);
                break;
            case CAPACITOR:
                printf("Component: Capacitor: %s, Value: %.2f Farads\n", comp->name, comp->value);
                // For simplicity, assume it charges to 10V
                comp->voltage = 10.0;
                comp->current = comp->voltage / (comp->value * 1e-6); // Charging equation
                printf("Charging current through %s: %.2f A\n", comp->name, comp->current);
                break;
            case INDUCTOR:
                printf("Component: Inductor: %s, Value: %.2f Henries\n", comp->name, comp->value);
                // Assume a sudden change in current
                comp->current = 1.0; // 1 A for simulation purposes
                comp->voltage = comp->value * (comp->current / 0.01); // dI/dt = current change / dt
                printf("Voltage across %s: %.2f V\n", comp->name, comp->voltage);
                break;
            case SOURCE:
                printf("Component: Voltage Source: %s, Voltage: %.2f V\n", comp->name, comp->voltage);
                comp->current = comp->voltage / 1.0; // Assume a 1 Ohm load for simplicity
                printf("Current supplied by %s: %.2f A\n", comp->name, comp->current);
                break;
        }
        printf("----------------------------------------\n");
    }
}

int main() {
    Circuit myCircuit = { .count = 0 };

    printf("Welcome to the Peaceful Circuit Simulator!\n");
    addComponent(&myCircuit, RESISTOR, "R1", 100.0);      // 100 Ohm resistor
    addComponent(&myCircuit, CAPACITOR, "C1", 1e-6);      // 1 µF capacitor
    addComponent(&myCircuit, INDUCTOR, "L1", 0.01);       // 10 mH inductor
    addComponent(&myCircuit, SOURCE, "V1", 10.0);         // 10 V source

    simulateCircuit(&myCircuit);

    printf("Thank you for using the Peaceful Circuit Simulator. Goodbye!\n");
    return 0;
}