//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_COMPONENTS 100
#define MAX_NODES 10

typedef enum { RESISTOR, CAPACITOR, INDUCTOR, SOURCE } ComponentType;

typedef struct {
    ComponentType type;
    int node1;
    int node2;
    double value; // resistance in ohms, capacitance in farads, inductance in henries, or voltage in volts
} Component;

typedef struct {
    Component components[MAX_COMPONENTS];
    int component_count;
} Circuit;

typedef struct {
    double voltage[MAX_NODES];
    double current[MAX_COMPONENTS];
} AnalysisResult;

void initCircuit(Circuit *circuit) {
    circuit->component_count = 0;
}

void addComponent(Circuit *circuit, ComponentType type, int node1, int node2, double value) {
    if (circuit->component_count >= MAX_COMPONENTS) {
        printf("Error: Maximum components reached.\n");
        return;
    }
    circuit->components[circuit->component_count++] = (Component){type, node1, node2, value};
}

void printCircuit(const Circuit *circuit) {
    printf("Circuit Components:\n");
    for (int i = 0; i < circuit->component_count; ++i) {
        Component c = circuit->components[i];
        switch (c.type) {
            case RESISTOR:
                printf("Resistor: %d -- %d, R = %.2f Ohms\n", c.node1, c.node2, c.value);
                break;
            case CAPACITOR:
                printf("Capacitor: %d -- %d, C = %.6f F\n", c.node1, c.node2, c.value);
                break;
            case INDUCTOR:
                printf("Inductor: %d -- %d, L = %.2f H\n", c.node1, c.node2, c.value);
                break;
            case SOURCE:
                printf("Voltage Source: %d -- %d, V = %.2f V\n", c.node1, c.node2, c.value);
                break;
        }
    }
}

void analyzeCircuit(const Circuit *circuit, AnalysisResult *result) {
    // Placeholder for analysis (assuming simple current/voltage equations)
    for (int i = 0; i < circuit->component_count; ++i) {
        Component c = circuit->components[i];
        if (c.type == SOURCE) {
            result->voltage[c.node1] = c.value;
            result->current[i] = c.value / 1000; // Arbitrary small current flow
        } else if (c.type == RESISTOR) {
            result->current[i] = result->voltage[c.node1] / c.value;
            result->current[i] *= -1; // Inverse direction
        }
    }
}

void printResults(const AnalysisResult *result, int node_count) {
    printf("\nResulting voltages and currents:\n");
    for (int i = 0; i < node_count; ++i) {
        printf("Voltage at Node %d: %.2f V\n", i, result->voltage[i]);
    }
    printf("\nCurrent through components:\n");
    for (int i = 0; i < MAX_COMPONENTS; ++i) {
        if (result->current[i] != 0) {
            printf("Current through Component %d: %.2f A\n", i, result->current[i]);
        }
    }
}

int main() {
    Circuit myCircuit;
    AnalysisResult result = {{0}, {0}};
    
    initCircuit(&myCircuit);
    addComponent(&myCircuit, RESISTOR, 0, 1, 100);   // 100 Ohm Resistor
    addComponent(&myCircuit, SOURCE, 1, 0, 12);       // 12V Source
    addComponent(&myCircuit, CAPACITOR, 1, 2, 0.001); // 1000µF Capacitor
    addComponent(&myCircuit, INDUCTOR, 2, 0, 0.1);    // 0.1 H Inductor
    
    printCircuit(&myCircuit);
    
    analyzeCircuit(&myCircuit, &result);
    printResults(&result, MAX_NODES);
    
    return 0;
}