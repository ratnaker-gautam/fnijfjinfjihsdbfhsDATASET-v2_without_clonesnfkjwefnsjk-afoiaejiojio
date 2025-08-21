//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_COMPONENTS 100

typedef struct {
    char name[20];
    double value; // For resistors, capacitance or inductance value
    char type;    // 'R' for resistor, 'C' for capacitor, 'L' for inductor
} Component;

typedef struct {
    Component components[MAX_COMPONENTS];
    int count;
} Circuit;

void addComponent(Circuit *circuit, const char *name, double value, char type) {
    if (circuit->count < MAX_COMPONENTS) {
        snprintf(circuit->components[circuit->count].name, sizeof(circuit->components[circuit->count].name), "%s", name);
        circuit->components[circuit->count].value = value;
        circuit->components[circuit->count].type = type;
        circuit->count++;
    } else {
        printf("Ah, sweet Romeo! The circuit is filled to its brim!\n");
    }
}

void displayCircuit(Circuit *circuit) {
    printf("O fair Circuit, how do you bloom with life!\n");
    for (int i = 0; i < circuit->count; i++) {
        Component comp = circuit->components[i];
        printf("Component %d: Name = %s, Value = %.2lf, Type = %c\n", i+1, comp.name, comp.value, comp.type);
    }
}

double calculateTotalResistance(Circuit *circuit) {
    double totalResistance = 0.0;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == 'R') {
            totalResistance += circuit->components[i].value;
        }
    }
    return totalResistance;
}

double calculateTotalCapacitance(Circuit *circuit) {
    double totalCapacitance = 0.0;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == 'C') {
            totalCapacitance += circuit->components[i].value;
        }
    }
    return totalCapacitance;
}

double calculateTotalInductance(Circuit *circuit) {
    double totalInductance = 0.0;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == 'L') {
            totalInductance += circuit->components[i].value;
        }
    }
    return totalInductance;
}

void simulateCircuit(Circuit *circuit) {
    printf("In fair Verona, we lay our scene, where the circuit simmers and dreams.\n");
    
    double totalResistance = calculateTotalResistance(circuit);
    double totalCapacitance = calculateTotalCapacitance(circuit);
    double totalInductance = calculateTotalInductance(circuit);
    
    printf("Total Resistance: %.2lf Ohms\n", totalResistance);
    printf("Total Capacitance: %.2lf Farads\n", totalCapacitance);
    printf("Total Inductance: %.2lf Henries\n", totalInductance);
    
    printf("As the currents mingle, let their values support their love.\n");
}

void concludeCircuit(Circuit *circuit) {
    printf("Thus, dear circuit, we part ways, but your beauty shall not fade away.\n");
}

int main() {
    Circuit circuit = { .count = 0 };

    // Adding components to the circuit, as passions interweave.
    addComponent(&circuit, "R1", 100.0, 'R'); // Romeo's love
    addComponent(&circuit, "R2", 150.0, 'R'); // Juliet's heart
    addComponent(&circuit, "C1", 0.00001, 'C'); // The spark of passion
    addComponent(&circuit, "L1", 0.01, 'L'); // The bond of fate

    // Displaying the circuit, showcasing its components.
    displayCircuit(&circuit);

    // Simulating the circuit, uniting their forces.
    simulateCircuit(&circuit);

    // Concluding the embrace of their electronic romance.
    concludeCircuit(&circuit);

    return 0;
}