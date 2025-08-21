//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_COMPONENTS 100

typedef enum {
    RESISTOR,
    CAPACITOR,
    INDUCTOR,
    UNKNOWN
} ComponentType;

typedef struct {
    ComponentType type;
    char name[20];
    float value; // in Ohms for resistor, Farads for capacitor, Henries for inductor
} Component;

typedef struct {
    Component components[MAX_COMPONENTS];
    int count;
} Circuit;

void initCircuit(Circuit *circuit) {
    circuit->count = 0;
}

void addComponent(Circuit *circuit, const char *name, ComponentType type, float value) {
    if (circuit->count >= MAX_COMPONENTS) {
        printf("Circuit is full! Cannot add more components.\n");
        return;
    }
    strcpy(circuit->components[circuit->count].name, name);
    circuit->components[circuit->count].type = type;
    circuit->components[circuit->count].value = value;
    circuit->count++;
}

void listComponents(const Circuit *circuit) {
    printf("Circuit Components:\n");
    for (int i = 0; i < circuit->count; i++) {
        switch (circuit->components[i].type) {
            case RESISTOR:
                printf("Resistor: %s, Value: %.2f Ohms\n", 
                        circuit->components[i].name, 
                        circuit->components[i].value);
                break;
            case CAPACITOR:
                printf("Capacitor: %s, Value: %.2f Farads\n", 
                        circuit->components[i].name, 
                        circuit->components[i].value);
                break;
            case INDUCTOR:
                printf("Inductor: %s, Value: %.2f Henries\n", 
                        circuit->components[i].name, 
                        circuit->components[i].value);
                break;
            default:
                printf("Unknown Component: %s\n", 
                       circuit->components[i].name);
        }
    }
}

float totalResistance(const Circuit *circuit) {
    float total = 0;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == RESISTOR) {
            total += circuit->components[i].value;
        }
    }
    return total;
}

float totalCapacitance(const Circuit *circuit) {
    float total = 0;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == CAPACITOR) {
            total += circuit->components[i].value;
        }
    }
    return total;
}

float totalInductance(const Circuit *circuit) {
    float total = 0;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == INDUCTOR) {
            total += circuit->components[i].value;
        }
    }
    return total;
}

void simulateCircuit(const Circuit *circuit) {
    printf("Simulating circuit calculations...\n");
    float resistance = totalResistance(circuit);
    float capacitance = totalCapacitance(circuit);
    float inductance = totalInductance(circuit);

    printf("Total Resistance: %.2f Ohms\n", resistance);
    printf("Total Capacitance: %.2f Farads\n", capacitance);
    printf("Total Inductance: %.2f Henries\n", inductance);
}

int main() {
    Circuit myCircuit;
    initCircuit(&myCircuit);

    addComponent(&myCircuit, "R1", RESISTOR, 1000);
    addComponent(&myCircuit, "C1", CAPACITOR, 0.00001);
    addComponent(&myCircuit, "L1", INDUCTOR, 0.1);
    addComponent(&myCircuit, "R2", RESISTOR, 470);
    addComponent(&myCircuit, "C2", CAPACITOR, 0.0001);

    listComponents(&myCircuit);
    simulateCircuit(&myCircuit);

    return 0;
}