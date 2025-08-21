//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: automated
#include <stdio.h>
#include <stdlib.h>

#define MAX_COMPONENTS 100

typedef enum {
    RESISTOR,
    CAPACITOR,
    VOLTAGE_SOURCE
} ComponentType;

typedef struct {
    ComponentType type;
    char name[10];
    double value; // Ohms for resistors, Farads for capacitors, Volts for voltage sources
} Component;

typedef struct {
    Component components[MAX_COMPONENTS];
    int count;
} Circuit;

void addComponent(Circuit *circuit, ComponentType type, const char *name, double value) {
    if (circuit->count >= MAX_COMPONENTS) {
        printf("Cannot add more components, limit reached.\n");
        return;
    }
    circuit->components[circuit->count].type = type;
    snprintf(circuit->components[circuit->count].name, sizeof(circuit->components[circuit->count].name), "%s", name);
    circuit->components[circuit->count].value = value;
    circuit->count++;
}

double totalResistanceSeries(Circuit *circuit) {
    double total = 0.0;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == RESISTOR) {
            total += circuit->components[i].value;
        }
    }
    return total;
}

double totalResistanceParallel(Circuit *circuit) {
    double total = 0.0;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == RESISTOR) {
            total += 1.0 / circuit->components[i].value;
        }
    }
    return total > 0 ? 1.0 / total : 0;
}

double capacitorCharge(double voltage, double capacitance) {
    return voltage * capacitance;
}

void displayCircuit(Circuit *circuit) {
    printf("\nCircuit Components:\n");
    for (int i = 0; i < circuit->count; i++) {
        const char *type_str = (circuit->components[i].type == RESISTOR) ? "Resistor" :
                               (circuit->components[i].type == CAPACITOR) ? "Capacitor" :
                               "Voltage Source";
        printf("%s %s: %.2f\n", type_str, circuit->components[i].name, circuit->components[i].value);
    }
}

int main() {
    Circuit myCircuit;
    myCircuit.count = 0;

    addComponent(&myCircuit, RESISTOR, "R1", 100.0);
    addComponent(&myCircuit, RESISTOR, "R2", 200.0);
    addComponent(&myCircuit, CAPACITOR, "C1", 0.001);
    addComponent(&myCircuit, VOLTAGE_SOURCE, "V1", 12.0);

    displayCircuit(&myCircuit);

    double total_r_series = totalResistanceSeries(&myCircuit);
    double total_r_parallel = totalResistanceParallel(&myCircuit);
    double charge = capacitorCharge(myCircuit.components[2].value, myCircuit.components[2].value); // Assuming C1

    printf("\nTotal Resistance in Series: %.2f Ohms\n", total_r_series);
    printf("Total Resistance in Parallel: %.2f Ohms\n", total_r_parallel);
    printf("Charge on Capacitor C1: %.3f Coulombs\n", charge);

    return 0;
}