//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMPONENTS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    double value;  // Ohms for resistors, Farads for capacitors, Henries for inductors
    char type;     // 'R' for Resistor, 'C' for Capacitor, 'L' for Inductor, 'V' for Voltage source
} Component;

typedef struct {
    Component components[MAX_COMPONENTS];
    int componentCount;
} Circuit;

void addComponent(Circuit *circuit, char type, const char *name, double value) {
    if (circuit->componentCount < MAX_COMPONENTS) {
        Component comp;
        comp.type = type;
        strncpy(comp.name, name, MAX_NAME_LENGTH);
        comp.value = value;
        
        circuit->components[circuit->componentCount++] = comp;
    } else {
        printf("Cannot add more components. Maximum limit reached.\n");
    }
}

void displayCircuit(const Circuit *circuit) {
    printf("Circuit Components:\n");
    for (int i = 0; i < circuit->componentCount; i++) {
        Component c = circuit->components[i];
        printf("%s - %s: %.2f\n", c.name, (c.type == 'R') ? "Resistor" : (c.type == 'C') ? "Capacitor" : (c.type == 'L') ? "Inductor" : "Voltage Source", c.value);
    }
}

double computeTotalResistance(const Circuit *circuit) {
    double totalR = 0.0;
    for (int i = 0; i < circuit->componentCount; i++) {
        if (circuit->components[i].type == 'R') {
            totalR += circuit->components[i].value;
        }
    }
    return totalR;
}

void simulateCircuit(const Circuit *circuit) {
    printf("\nSimulating circuit...\n");
    double totalResistance = computeTotalResistance(circuit);
    printf("Total Resistance in the circuit is: %.2f Ohms\n", totalResistance);
}

int main() {
    Circuit myCircuit;
    myCircuit.componentCount = 0;

    // Adding components to the circuit
    addComponent(&myCircuit, 'R', "R1", 220.0);
    addComponent(&myCircuit, 'R', "R2", 330.0);
    addComponent(&myCircuit, 'C', "C1", 0.001);
    addComponent(&myCircuit, 'L', "L1", 0.5);
    addComponent(&myCircuit, 'V', "V1", 12.0);

    // Displaying the circuit
    displayCircuit(&myCircuit);

    // Simulating the circuit
    simulateCircuit(&myCircuit);

    return 0;
}