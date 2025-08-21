//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_COMPONENTS 100

typedef enum {
    RESISTOR,
    CAPACITOR,
    INDUCTOR,
    VOLTAGE_SOURCE,
    CURRENT_SOURCE
} ComponentType;

typedef struct {
    ComponentType type;
    char name[20];
    double value; // in Ohms for resistors, Farads for capacitors, Henries for inductors, volts for sources, amps for current sources
    double voltage; // Voltage across the component
    double current; // Current through the component
} Component;

typedef struct {
    Component components[MAX_COMPONENTS];
    int componentCount;
} Circuit;

Circuit circuit;

void addComponent(ComponentType type, const char* name, double value) {
    if (circuit.componentCount < MAX_COMPONENTS) {
        circuit.components[circuit.componentCount].type = type;
        snprintf(circuit.components[circuit.componentCount].name, sizeof(circuit.components[circuit.componentCount].name), "%s", name);
        circuit.components[circuit.componentCount].value = value;
        circuit.components[circuit.componentCount].voltage = 0;
        circuit.components[circuit.componentCount].current = 0;
        circuit.componentCount++;
    } else {
        printf("Error: Maximum component count reached!\n");
    }
}

void calculateCurrentAndVoltage() {
    // Simple series circuit analysis
    if (circuit.componentCount > 0) {
        double totalResistance = 0;
        double totalVoltage = 0;

        for (int i = 0; i < circuit.componentCount; i++) {
            if (circuit.components[i].type == RESISTOR) {
                totalResistance += circuit.components[i].value;
            } else if (circuit.components[i].type == VOLTAGE_SOURCE) {
                totalVoltage += circuit.components[i].value;
            }
        }

        double current = totalVoltage / totalResistance;

        for (int i = 0; i < circuit.componentCount; i++) {
            if (circuit.components[i].type == RESISTOR) {
                circuit.components[i].current = current;
                circuit.components[i].voltage = current * circuit.components[i].value;
            } else if (circuit.components[i].type == VOLTAGE_SOURCE) {
                circuit.components[i].voltage = circuit.components[i].value;
                circuit.components[i].current = 0; // Ideal voltage sources provide constant voltage, no current
            }
        }
    }
}

void printCircuit() {
    printf("Circuit Components:\n");
    for (int i = 0; i < circuit.componentCount; i++) {
        Component c = circuit.components[i];
        printf("Name: %s, Type: ", c.name);
        switch (c.type) {
            case RESISTOR: printf("Resistor (%.2f Ohm), ", c.value); break;
            case CAPACITOR: printf("Capacitor (%.2f F), ", c.value); break;
            case INDUCTOR: printf("Inductor (%.2f H), ", c.value); break;
            case VOLTAGE_SOURCE: printf("Voltage Source (%.2f V), ", c.value); break;
            case CURRENT_SOURCE: printf("Current Source (%.2f A), ", c.value); break;
        }
        printf("Voltage: %.2f V, Current: %.2f A\n", c.voltage, c.current);
    }
}

int main() {
    circuit.componentCount = 0;

    addComponent(RESISTOR, "R1", 1000); // Resistor 1k Ohm
    addComponent(VOLTAGE_SOURCE, "V1", 5); // Voltage Source 5V
    addComponent(RESISTOR, "R2", 2000); // Resistor 2k Ohm

    calculateCurrentAndVoltage();
    printCircuit();

    return 0;
}