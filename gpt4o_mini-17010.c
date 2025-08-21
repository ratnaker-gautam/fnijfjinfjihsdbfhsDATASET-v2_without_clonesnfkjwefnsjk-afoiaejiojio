//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_COMPONENTS 100

typedef enum { RESISTOR, CAPACITOR, INDUCTOR, VOLTAGE_SOURCE, CURRENT_SOURCE } ComponentType;

typedef struct {
    ComponentType type;
    char name[20];
    double value;
} Component;

typedef struct {
    Component components[MAX_COMPONENTS];
    int componentCount;
} Circuit;

Circuit circuit;

void addComponent(ComponentType type, const char* name, double value) {
    if (circuit.componentCount >= MAX_COMPONENTS) {
        printf("Cannot add more components. Maximum limit reached.\n");
        return;
    }
    circuit.components[circuit.componentCount].type = type;
    snprintf(circuit.components[circuit.componentCount].name, 20, "%s", name);
    circuit.components[circuit.componentCount].value = value;
    circuit.componentCount++;
}

void listComponents() {
    printf("Components in the circuit:\n");
    for (int i = 0; i < circuit.componentCount; i++) {
        Component comp = circuit.components[i];
        switch (comp.type) {
            case RESISTOR:
                printf("R: %s, Value: %.2f Ohms\n", comp.name, comp.value);
                break;
            case CAPACITOR:
                printf("C: %s, Value: %.2f Farads\n", comp.name, comp.value);
                break;
            case INDUCTOR:
                printf("L: %s, Value: %.2f Henries\n", comp.name, comp.value);
                break;
            case VOLTAGE_SOURCE:
                printf("V: %s, Value: %.2f Volts\n", comp.name, comp.value);
                break;
            case CURRENT_SOURCE:
                printf("I: %s, Value: %.2f Amperes\n", comp.name, comp.value);
                break;
        }
    }
}

double calculateTotalResistance() {
    double totalResistance = 0.0;
    for (int i = 0; i < circuit.componentCount; i++) {
        if (circuit.components[i].type == RESISTOR) {
            totalResistance += circuit.components[i].value;
        }
    }
    return totalResistance;
}

double calculateEquivalentCapacitance() {
    double totalCapacitance = 0.0;
    for (int i = 0; i < circuit.componentCount; i++) {
        if (circuit.components[i].type == CAPACITOR) {
            totalCapacitance += circuit.components[i].value;
        }
    }
    return totalCapacitance;
}

void simulateCircuit() {
    double totalResistance = calculateTotalResistance();
    double totalCapacitance = calculateEquivalentCapacitance();
    
    printf("Total Resistance in the circuit: %.2f Ohms\n", totalResistance);
    printf("Total Capacitance in the circuit: %.2f Farads\n", totalCapacitance);
    
    if (totalResistance > 0) {
        double voltage = 10.0; // Assume a voltage source of 10V
        double current = voltage / totalResistance;
        printf("Using Ohm's Law: Current = Voltage / Resistance = %.2f Amperes\n", current);
    }
    
    if (totalCapacitance > 0) {
        double frequency = 60.0; // Assume a signal frequency of 60Hz
        double reactance = 1 / (2 * M_PI * frequency * totalCapacitance);
        printf("Capacitive Reactance at %.2f Hz: %.2f Ohms\n", frequency, reactance);
    }
}

int main() {
    circuit.componentCount = 0;

    addComponent(RESISTOR, "R1", 100.0);
    addComponent(CAPACITOR, "C1", 0.001);
    addComponent(INDUCTOR, "L1", 0.01);
    addComponent(VOLTAGE_SOURCE, "V1", 10.0);
    addComponent(CURRENT_SOURCE, "I1", 2.0);
    addComponent(RESISTOR, "R2", 220.0);

    listComponents();
    simulateCircuit();

    return 0;
}