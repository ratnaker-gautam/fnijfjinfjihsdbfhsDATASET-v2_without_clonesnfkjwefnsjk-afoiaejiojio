//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: minimalist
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
    double value; // Resistance in Ohms, Capacitance in Farads, Inductance in Henrys, Voltage in Volts, Current in Amperes
} Component;

typedef struct {
    Component components[MAX_COMPONENTS];
    int count;
} Circuit;

void initCircuit(Circuit* circuit) {
    circuit->count = 0;
}

int addComponent(Circuit* circuit, ComponentType type, double value) {
    if (circuit->count >= MAX_COMPONENTS) {
        printf("Circuit is full. Cannot add more components.\n");
        return 0;
    }
    circuit->components[circuit->count].type = type;
    circuit->components[circuit->count].value = value;
    circuit->count++;
    return 1;
}

void printCircuit(const Circuit* circuit) {
    printf("Circuit Components:\n");
    for (int i = 0; i < circuit->count; i++) {
        switch (circuit->components[i].type) {
            case RESISTOR:
                printf("Resistor: %.2f Ohms\n", circuit->components[i].value);
                break;
            case CAPACITOR:
                printf("Capacitor: %.2f Farads\n", circuit->components[i].value);
                break;
            case INDUCTOR:
                printf("Inductor: %.2f Henrys\n", circuit->components[i].value);
                break;
            case VOLTAGE_SOURCE:
                printf("Voltage Source: %.2f Volts\n", circuit->components[i].value);
                break;
            case CURRENT_SOURCE:
                printf("Current Source: %.2f Amperes\n", circuit->components[i].value);
                break;
        }
    }
}

double calculateTotalResistance(const Circuit* circuit) {
    double totalResistance = 0.0;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == RESISTOR) {
            totalResistance += circuit->components[i].value;
        }
    }
    return totalResistance;
}

double calculateImpedance(const Circuit* circuit) {
    double totalImpedance = 0.0;
    for (int i = 0; i < circuit->count; i++) {
        switch (circuit->components[i].type) {
            case RESISTOR:
                totalImpedance += circuit->components[i].value;
                break;
            case CAPACITOR:
                totalImpedance += 1.0 / (2 * M_PI * 50 * circuit->components[i].value);
                break;
            case INDUCTOR:
                totalImpedance += 2 * M_PI * 50 * circuit->components[i].value;
                break;
            default:
                break;
        }
    }
    return totalImpedance;
}

int main() {
    Circuit myCircuit;
    initCircuit(&myCircuit);
    
    addComponent(&myCircuit, RESISTOR, 100.0);
    addComponent(&myCircuit, VOLTAGE_SOURCE, 12.0);
    addComponent(&myCircuit, CAPACITOR, 0.0001);
    addComponent(&myCircuit, INDUCTOR, 0.01);
    addComponent(&myCircuit, RESISTOR, 220.0);
    
    printCircuit(&myCircuit);
    
    double totalResistance = calculateTotalResistance(&myCircuit);
    double totalImpedance = calculateImpedance(&myCircuit);
    
    printf("Total Resistance: %.2f Ohms\n", totalResistance);
    printf("Total Impedance: %.2f Ohms\n", totalImpedance);
    
    return 0;
}