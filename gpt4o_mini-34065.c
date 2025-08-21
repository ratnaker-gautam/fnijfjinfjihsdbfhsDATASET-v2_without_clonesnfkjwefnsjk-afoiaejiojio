//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_COMPONENTS 100

typedef struct {
    char name[20];
    char type[10]; // resistance, capacitor, etc.
    double value;  // résistance in ohms, capacitance in farads, etc.
    double voltage; // voltage across the component
    double current; // current through the component
} Component;

Component circuit[MAX_COMPONENTS];
int componentCount = 0;

void addComponent(const char* name, const char* type, double value) {
    if (componentCount < MAX_COMPONENTS) {
        strcpy(circuit[componentCount].name, name);
        strcpy(circuit[componentCount].type, type);
        circuit[componentCount].value = value;
        circuit[componentCount].voltage = 0.0;
        circuit[componentCount].current = 0.0;
        componentCount++;
    } else {
        printf("Error: Component list full, cannot add %s.\n", name);
    }
}

void calculateCurrent() {
    for (int i = 0; i < componentCount; i++) {
        if (strcmp(circuit[i].type, "resistor") == 0) {
            double voltage = circuit[i].voltage;
            double resistance = circuit[i].value;
            circuit[i].current = voltage / resistance;
        }
        else if (strcmp(circuit[i].type, "capacitor") == 0) {
            double voltage = circuit[i].voltage;
            circuit[i].current = (circuit[i].value != 0) ? voltage / circuit[i].value : 0;
        }
    }
}

void calculateVoltage() {
    for (int i = 0; i < componentCount; i++) {
        if (strcmp(circuit[i].type, "resistor") == 0) {
            double current = circuit[i].current;
            double resistance = circuit[i].value;
            circuit[i].voltage = current * resistance;
        }
        else if (strcmp(circuit[i].type, "capacitor") == 0) {
            // Voltage across a capacitor is defined as Q/C.
            // In this case, we simply use V = I * C for simplicity.
            double current = circuit[i].current;
            double capacitance = circuit[i].value;
            circuit[i].voltage = current * capacitance;
        }
    }
}

void printCircuit() {
    printf("Current Circuit Configuration:\n");
    printf("---------------------------------------------------\n");
    printf("%-15s %-10s %-10s %-10s %-10s\n", "Name", "Type", "Value", "Voltage", "Current");
    for (int i = 0; i < componentCount; i++) {
        printf("%-15s %-10s %-10.2f %-10.2f %-10.2f\n",
               circuit[i].name,
               circuit[i].type,
               circuit[i].value,
               circuit[i].voltage,
               circuit[i].current);
    }
    printf("---------------------------------------------------\n");
}

int main() {
    printf("Welcome to the Classical Circuit Simulator!\n");

    // Adding components
    addComponent("Resistor1", "resistor", 1000.0); // 1k ohm
    addComponent("Capacitor1", "capacitor", 0.001); // 1000 uF

    // Setting voltage (for simulation purposes)
    circuit[0].voltage = 10.0; // Voltage across Resistor1
    circuit[1].voltage = 5.0;   // Voltage across Capacitor1

    // Calculate current and voltage
    calculateCurrent();
    calculateVoltage();

    // Print Circuit
    printCircuit();

    return 0;
}