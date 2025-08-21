//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_COMPONENTS 100

typedef enum { RESISTOR, CAPACITOR, INDUCTOR } ComponentType;

typedef struct {
    ComponentType type;
    char name[20];
    double value; // Ohms for Resistor, Farads for Capacitor, Henrys for Inductor
} Component;

typedef struct {
    Component components[MAX_COMPONENTS];
    int count;
} Circuit;

// Function declarations
void addComponent(Circuit *circuit, ComponentType type, const char *name, double value);
void displayCircuit(const Circuit *circuit);
double calculateEquivalentResistance(const Circuit *circuit);
double calculateCapacitanceSeries(const Circuit *circuit);
double calculateInductanceParallel(const Circuit *circuit);

int main() {
    Circuit myCircuit;
    myCircuit.count = 0;
    
    // Adding components to the circuit
    addComponent(&myCircuit, RESISTOR, "R1", 100.0);
    addComponent(&myCircuit, RESISTOR, "R2", 200.0);
    addComponent(&myCircuit, RESISTOR, "R3", 300.0);
    addComponent(&myCircuit, CAPACITOR, "C1", 0.001);
    addComponent(&myCircuit, INDUCTOR, "L1", 0.01);
    
    // Display circuit components
    displayCircuit(&myCircuit);
    
    // Calculate equivalent resistance for resistors in series
    double equivalentResistance = calculateEquivalentResistance(&myCircuit);
    printf("Total Resistance in Series: %.2f Ohms\n", equivalentResistance);
    
    // Calculate total capacitance for capacitors in series
    double totalCapacitance = calculateCapacitanceSeries(&myCircuit);
    printf("Total Capacitance in Series: %.4f Farads\n", totalCapacitance);
    
    // Calculate total inductance for inductors in parallel
    double totalInductance = calculateInductanceParallel(&myCircuit);
    printf("Total Inductance in Parallel: %.4f Henrys\n", totalInductance);
    
    return 0;
}

void addComponent(Circuit *circuit, ComponentType type, const char *name, double value) {
    if (circuit->count < MAX_COMPONENTS) {
        Component newComponent;
        newComponent.type = type;
        strncpy(newComponent.name, name, sizeof(newComponent.name) - 1);
        newComponent.value = value;
        circuit->components[circuit->count++] = newComponent;
    } else {
        printf("Error: Circuit is full. Cannot add more components.\n");
    }
}

void displayCircuit(const Circuit *circuit) {
    printf("Circuit Components:\n");
    for (int i = 0; i < circuit->count; i++) {
        const Component *comp = &circuit->components[i];
        char *typeStr = (comp->type == RESISTOR) ? "Resistor" :
                        (comp->type == CAPACITOR) ? "Capacitor" : "Inductor";
        printf("%s: %s - %.2f\n", typeStr, comp->name, comp->value);
    }
}

double calculateEquivalentResistance(const Circuit *circuit) {
    double totalResistance = 0.0;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == RESISTOR) {
            totalResistance += circuit->components[i].value;
        }
    }
    return totalResistance;
}

double calculateCapacitanceSeries(const Circuit *circuit) {
    double totalCapacitanceInverse = 0.0;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == CAPACITOR) {
            totalCapacitanceInverse += 1.0 / circuit->components[i].value;
        }
    }
    if (totalCapacitanceInverse != 0.0) {
        return 1.0 / totalCapacitanceInverse;
    }
    return 0.0;  // No capacitors
}

double calculateInductanceParallel(const Circuit *circuit) {
    double totalInductanceInverse = 0.0;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == INDUCTOR) {
            totalInductanceInverse += 1.0 / circuit->components[i].value;
        }
    }
    if (totalInductanceInverse != 0.0) {
        return 1.0 / totalInductanceInverse;
    }
    return 0.0;  // No inductors
}