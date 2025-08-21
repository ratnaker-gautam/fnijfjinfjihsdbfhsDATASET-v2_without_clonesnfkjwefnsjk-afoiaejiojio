//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMPONENTS 100

typedef struct {
    char type[10]; // Type could be "R", "C", "L", "V", "I"
    char name[10];
    double value; // Value of the component (e.g. resistance, capacitance)
    double voltage; // Voltage across the component
    double current; // Current through the component
} Component;

typedef struct {
    Component components[MAX_COMPONENTS];
    int count;
} Circuit;

void addComponent(Circuit *circuit, const char *type, const char *name, double value) {
    if (circuit->count >= MAX_COMPONENTS) {
        printf("Maximum number of components reached!\n");
        return;
    }
    strcpy(circuit->components[circuit->count].type, type);
    strcpy(circuit->components[circuit->count].name, name);
    circuit->components[circuit->count].value = value;
    circuit->components[circuit->count].voltage = 0;
    circuit->components[circuit->count].current = 0;
    circuit->count++;
}

void simulate(Circuit *circuit) {
    double totalResistance = 0;
    double totalVoltage = 0;
    
    for (int i = 0; i < circuit->count; i++) {
        if (strcmp(circuit->components[i].type, "R") == 0) {
            totalResistance += circuit->components[i].value;
        } else if (strcmp(circuit->components[i].type, "V") == 0) {
            totalVoltage = circuit->components[i].value;
        }
    }

    // Ohm's Law: V = IR => I = V/R
    double totalCurrent = totalVoltage / totalResistance;

    for (int i = 0; i < circuit->count; i++) {
        if (strcmp(circuit->components[i].type, "R") == 0) {
            circuit->components[i].current = totalCurrent;
            circuit->components[i].voltage = totalCurrent * circuit->components[i].value;
        } else if (strcmp(circuit->components[i].type, "V") == 0) {
            circuit->components[i].voltage = circuit->components[i].value;
        }
    }
}

void displayCircuit(const Circuit *circuit) {
    printf("\n--- Circuit Components ---\n");
    for (int i = 0; i < circuit->count; i++) {
        printf("Name: %s, Type: %s, Value: %.2lf, Voltage: %.2lf, Current: %.2lf\n",
               circuit->components[i].name,
               circuit->components[i].type,
               circuit->components[i].value,
               circuit->components[i].voltage,
               circuit->components[i].current);
    }
}

int main() {
    Circuit circuit;
    circuit.count = 0;

    addComponent(&circuit, "R", "R1", 100);  // 100 Ohm Resistor
    addComponent(&circuit, "R", "R2", 200);  // 200 Ohm Resistor
    addComponent(&circuit, "V", "V1", 10);   // 10 Volt Voltage Source

    simulate(&circuit);
    displayCircuit(&circuit);
    
    return 0;
}