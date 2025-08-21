//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_COMPONENTS 100

typedef enum { RESISTOR, CAPACITOR, INDUCTOR, VOLTAGE_SOURCE, CURRENT_SOURCE } ComponentType;

typedef struct {
    ComponentType type;
    char name[20];
    double value; // Ohms for resistors, Farads for capacitors, Henries for inductors, Volts for voltage source, Amperes for current source
} Component;

Component components[MAX_COMPONENTS];
int componentCount = 0;

void addComponent(ComponentType type, const char *name, double value) {
    if (componentCount < MAX_COMPONENTS) {
        components[componentCount].type = type;
        strncpy(components[componentCount].name, name, sizeof(components[componentCount].name) - 1);
        components[componentCount].value = value;
        componentCount++;
    } else {
        printf("Max component limit reached!\n");
    }
}

void printComponents() {
    printf("Circuit Components:\n");
    for (int i = 0; i < componentCount; i++) {
        const char *typeStr = "";
        switch (components[i].type) {
            case RESISTOR: typeStr = "Resistor"; break;
            case CAPACITOR: typeStr = "Capacitor"; break;
            case INDUCTOR: typeStr = "Inductor"; break;
            case VOLTAGE_SOURCE: typeStr = "Voltage Source"; break;
            case CURRENT_SOURCE: typeStr = "Current Source"; break;
        }
        printf("%s %s: %.2f\n", typeStr, components[i].name, components[i].value);
    }
}

double calculateTotalResistance() {
    double totalResistance = 0;
    for (int i = 0; i < componentCount; i++) {
        if (components[i].type == RESISTOR) {
            totalResistance += components[i].value;
        }
    }
    return totalResistance;
}

double calculateVoltageAcross(ComponentType type, double current) {
    if (type == RESISTOR) {
        return current * calculateTotalResistance();
    }
    return 0; // Only resistors generate voltage in this simple model
}

void simulateCircuit() {
    double totalResistance = calculateTotalResistance();
    printf("Total Resistance: %.2f Ohms\n", totalResistance);
    
    double voltage = 10.0; // Assume a fixed voltage of 10V for simulation
    if (totalResistance > 0) {
        double current = voltage / totalResistance;
        printf("Total Current: %.2f A\n", current);
        for (int i = 0; i < componentCount; i++) {
            if (components[i].type == RESISTOR) {
                double voltageAcross = calculateVoltageAcross(components[i].type, current);
                printf("Voltage across %s: %.2f V\n", components[i].name, voltageAcross);
            }
        }
    } else {
        printf("No resistors in the circuit. Current cannot be calculated.\n");
    }
}

int main() {
    addComponent(RESISTOR, "R1", 100);
    addComponent(RESISTOR, "R2", 200);
    addComponent(CAPACITOR, "C1", 0.001);
    addComponent(VOLTAGE_SOURCE, "V1", 10);
    addComponent(CURRENT_SOURCE, "I1", 2.0);

    printComponents();
    simulateCircuit();
    
    return 0;
}