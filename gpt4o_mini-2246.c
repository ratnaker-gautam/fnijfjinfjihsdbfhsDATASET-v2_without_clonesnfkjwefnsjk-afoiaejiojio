//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_COMPONENTS 100

typedef enum { RESISTOR, CAPACITOR, VOLTAGE_SOURCE } ComponentType;

typedef struct {
    ComponentType type;
    char name[20];
    double value; // Resistance in Ohms, Capacitance in Farads, Voltage in Volts
} Component;

typedef struct {
    Component component[MAX_COMPONENTS];
    int count;
} Circuit;

void initCircuit(Circuit *circuit) {
    circuit->count = 0;
}

void addComponent(Circuit *circuit, ComponentType type, const char *name, double value) {
    if (circuit->count < MAX_COMPONENTS) {
        circuit->component[circuit->count].type = type;
        strncpy(circuit->component[circuit->count].name, name, sizeof(circuit->component[circuit->count].name) - 1);
        circuit->component[circuit->count].value = value;
        circuit->count++;
    } else {
        printf("Maximum components reached.\n");
    }
}

double calculateTotalResistance(Circuit *circuit) {
    double totalResistance = 0.0;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->component[i].type == RESISTOR) {
            totalResistance += circuit->component[i].value;
        }
    }
    return totalResistance;
}

double calculateTotalVoltage(Circuit *circuit) {
    double totalVoltage = 0.0;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->component[i].type == VOLTAGE_SOURCE) {
            totalVoltage += circuit->component[i].value;
        }
    }
    return totalVoltage;
}

void printCircuit(Circuit *circuit) {
    printf("Circuit Components:\n");
    for (int i = 0; i < circuit->count; i++) {
        const char *typeStr = circuit->component[i].type == RESISTOR ? "Resistor" :
                              circuit->component[i].type == CAPACITOR ? "Capacitor" : "Voltage Source";
        printf("%s: %s with value %lf\n", typeStr, circuit->component[i].name, circuit->component[i].value);
    }
}

int main() {
    Circuit myCircuit;
    initCircuit(&myCircuit);

    addComponent(&myCircuit, RESISTOR, "R1", 100.0);
    addComponent(&myCircuit, VOLTAGE_SOURCE, "V1", 5.0);
    addComponent(&myCircuit, RESISTOR, "R2", 200.0);
    addComponent(&myCircuit, CAPACITOR, "C1", 0.01);
    addComponent(&myCircuit, VOLTAGE_SOURCE, "V2", 3.0);

    printCircuit(&myCircuit);

    double totalResistance = calculateTotalResistance(&myCircuit);
    double totalVoltage = calculateTotalVoltage(&myCircuit);

    printf("Total Resistance in the Circuit: %lf Ohms\n", totalResistance);
    printf("Total Voltage in the Circuit: %lf Volts\n", totalVoltage);

    if (totalResistance != 0) {
        double current = totalVoltage / totalResistance;
        printf("Current flowing through the circuit: %lf Amps\n", current);
    } else {
        printf("No current can flow if total resistance is zero.\n");
    }

    return 0;
}