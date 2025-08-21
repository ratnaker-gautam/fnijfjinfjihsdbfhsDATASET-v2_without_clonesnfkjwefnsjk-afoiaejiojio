//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_NODES 100
#define MAX_ELEMENTS 100
#define PI 3.14159

typedef enum {
    RESISTOR,
    CAPACITOR,
    INDUCTOR,
    VOLTAGE_SOURCE,
    CURRENT_SOURCE
} ElementType;

typedef struct {
    char name[10];
    ElementType type;
    int node1;
    int node2;
    union {
        double resistance;  // For RESISTOR
        double capacitance; // For CAPACITOR
        double inductance;  // For INDUCTOR
        double voltage;     // For VOLTAGE_SOURCE
        double current;     // For CURRENT_SOURCE
    } value;
} CircuitElement;

typedef struct {
    CircuitElement elements[MAX_ELEMENTS];
    int elementCount;
    int nodeCount;
} Circuit;

void addElement(Circuit *circuit, const char *name, ElementType type, int n1, int n2, double val) {
    CircuitElement elem;
    strncpy(elem.name, name, 10);
    elem.type = type;
    elem.node1 = n1;
    elem.node2 = n2;

    switch (type) {
        case RESISTOR: elem.value.resistance = val; break;
        case CAPACITOR: elem.value.capacitance = val; break;
        case INDUCTOR: elem.value.inductance = val; break;
        case VOLTAGE_SOURCE: elem.value.voltage = val; break;
        case CURRENT_SOURCE: elem.value.current = val; break;
    }

    circuit->elements[circuit->elementCount++] = elem;
}

void displayCircuit(const Circuit *circuit) {
    printf("Circuit Elements:\n");
    for (int i = 0; i < circuit->elementCount; i++) {
        CircuitElement *elem = &circuit->elements[i];
        printf("Name: %s, Type: %d, Node1: %d, Node2: %d, ", elem->name, elem->type, elem->node1, elem->node2);
        
        switch (elem->type) {
            case RESISTOR: printf("Resistance: %.2f Ohm\n", elem->value.resistance); break;
            case CAPACITOR: printf("Capacitance: %.2f F\n", elem->value.capacitance); break;
            case INDUCTOR: printf("Inductance: %.2f H\n", elem->value.inductance); break;
            case VOLTAGE_SOURCE: printf("Voltage: %.2f V\n", elem->value.voltage); break;
            case CURRENT_SOURCE: printf("Current: %.2f A\n", elem->value.current); break;
        }
    }
}

double calculateVoltageDrop(const Circuit *circuit, int elementIndex) {
    CircuitElement *elem = &circuit->elements[elementIndex];
    double voltage = 0.0;

    if (elem->type == RESISTOR) {
        voltage = elem->value.resistance; // Placeholder calculation
    } else if (elem->type == VOLTAGE_SOURCE) {
        voltage = elem->value.voltage;
    }

    return voltage;
}

void simulateCircuit(Circuit *circuit) {
    printf("Simulating Circuit...\n");
    for (int i = 0; i < circuit->elementCount; i++) {
        double voltageDrop = calculateVoltageDrop(circuit, i);
        printf("Voltage Drop across %s: %.2f V\n", circuit->elements[i].name, voltageDrop);
    }
}

int main() {
    Circuit myCircuit = {.elementCount = 0, .nodeCount = 5};

    // Adding elements to the circuit
    addElement(&myCircuit, "R1", RESISTOR, 0, 1, 100.0);
    addElement(&myCircuit, "C1", CAPACITOR, 1, 2, 0.001);
    addElement(&myCircuit, "L1", INDUCTOR, 2, 3, 0.01);
    addElement(&myCircuit, "V1", VOLTAGE_SOURCE, 3, 0, 12.0);
    addElement(&myCircuit, "I1", CURRENT_SOURCE, 1, 3, 0.5);

    // Display the circuit
    displayCircuit(&myCircuit);
    // Simulate the circuit
    simulateCircuit(&myCircuit);

    return 0;
}