//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include <string.h>

#define MAX_COMPONENTS 100

typedef struct {
    char type[10]; // "Resistor", "Capacitor", "Inductor", "VoltageSource"
    double value; // given in Ohms, Farads, Henries, Volts respectively
    char name[20];
} Component;

typedef struct {
    Component components[MAX_COMPONENTS];
    int componentCount;
} Circuit;

double calculateCurrent(Circuit *circuit, double voltageSource);
double calculateVoltageDrop(Component *comp, double current);
void addComponent(Circuit *circuit, const char *type, double value, const char *name);

int main() {
    Circuit surrealCircuit;
    surrealCircuit.componentCount = 0;

    addComponent(&surrealCircuit, "Resistor", 1000, "First Dream");
    addComponent(&surrealCircuit, "Capacitor", 0.001, "Second Dream");
    addComponent(&surrealCircuit, "Inductor", 0.1, "Whispering Space");
    addComponent(&surrealCircuit, "VoltageSource", 10, "The Distant Light");

    double voltageSource = 10; // The voltage from the universe
    double current = calculateCurrent(&surrealCircuit, voltageSource);
    printf("In this surreal world, the current flowing is %.2f A\n", current);

    for (int i = 0; i < surrealCircuit.componentCount; i++) {
        Component comp = surrealCircuit.components[i];
        double voltageDrop = calculateVoltageDrop(&comp, current);
        printf("Voltage drop across %s (a %s) is %.2f V\n", comp.name, comp.type, voltageDrop);
    }

    return 0;
}

void addComponent(Circuit *circuit, const char *type, double value, const char *name) {
    if (circuit->componentCount >= MAX_COMPONENTS) {
        printf("The surreal dimensions of this circuit have been fulfilled!\n");
        return;
    }

    strcpy(circuit->components[circuit->componentCount].type, type);
    circuit->components[circuit->componentCount].value = value;
    strcpy(circuit->components[circuit->componentCount].name, name);
    circuit->componentCount++;
}

double calculateCurrent(Circuit *circuit, double voltageSource) {
    double totalResistance = 0.0;
    for (int i = 0; i < circuit->componentCount; i++) {
        if (strcmp(circuit->components[i].type, "Resistor") == 0) {
            totalResistance += circuit->components[i].value;
        } else if (strcmp(circuit->components[i].type, "Capacitor") == 0) {
            // Capacitors store energy, contributing to `reactance` instead
            // Not contributing to steady-state current in DC for simplicity
        }
    }

    if (totalResistance == 0) {
        printf("The surrealism has reached a point of infinite conductivity!\n");
        return INFINITY;
    }
    
    return voltageSource / totalResistance; // Ohm's Law: I = V/R
}

double calculateVoltageDrop(Component *comp, double current) {
    if (strcmp(comp->type, "Resistor") == 0) {
        return comp->value * current; // V = IR
    } else if (strcmp(comp->type, "Capacitor") == 0) {
        return 0; // Capacitors do not drop voltage in a DC steady state
    } else if (strcmp(comp->type, "Inductor") == 0) {
        // For a steady state in a DC circuit, inductor has no voltage drop
        return 0;
    } else if (strcmp(comp->type, "VoltageSource") == 0) {
        return comp->value; // Voltage source provides its stated voltage
    }
    
    return 0; // If no valid component type
}