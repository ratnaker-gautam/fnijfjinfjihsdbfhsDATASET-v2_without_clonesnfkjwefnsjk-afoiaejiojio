//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_COMPONENTS 100
#define MAX_NAME_LENGTH 30

typedef enum {
    RESISTOR,
    CAPACITOR,
    INDUCTOR,
    VOLTAGE_SOURCE,
    CURRENT_SOURCE
} ComponentType;

typedef struct {
    char name[MAX_NAME_LENGTH];
    ComponentType type;
    double value; // Ohms for resistors, Farads for capacitors, Henries for inductors, Volts for voltage sources and Amperes for current sources
} Component;

typedef struct {
    Component components[MAX_COMPONENTS];
    int count;
} Circuit;

void add_component(Circuit *circuit, const char *name, ComponentType type, double value) {
    if (circuit->count >= MAX_COMPONENTS) {
        printf("Error: Cannot add more components. Maximum limit reached.\n");
        return;
    }
    strcpy(circuit->components[circuit->count].name, name);
    circuit->components[circuit->count].type = type;
    circuit->components[circuit->count].value = value;
    circuit->count++;
}

void display_circuit(const Circuit *circuit) {
    printf("\nCircuit Components:\n");
    for (int i = 0; i < circuit->count; i++) {
        printf("Component %d: %s, Type: ", i+1, circuit->components[i].name);
        switch(circuit->components[i].type) {
            case RESISTOR:
                printf("Resistor, Value: %.2f Ohms\n", circuit->components[i].value);
                break;
            case CAPACITOR:
                printf("Capacitor, Value: %.2f Farads\n", circuit->components[i].value);
                break;
            case INDUCTOR:
                printf("Inductor, Value: %.2f Henries\n", circuit->components[i].value);
                break;
            case VOLTAGE_SOURCE:
                printf("Voltage Source, Value: %.2f Volts\n", circuit->components[i].value);
                break;
            case CURRENT_SOURCE:
                printf("Current Source, Value: %.2f Amperes\n", circuit->components[i].value);
                break;
        }
    }
}

double calculate_total_resistance(const Circuit *circuit) {
    double total_resistance = 0.0;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == RESISTOR) {
            total_resistance += circuit->components[i].value;
        }
    }
    return total_resistance;
}

double calculate_capacitance(const Circuit *circuit) {
    double total_capacitance = 0.0;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == CAPACITOR) {
            total_capacitance += circuit->components[i].value;
        }
    }
    return total_capacitance;
}

double calculate_inductance(const Circuit *circuit) {
    double total_inductance = 0.0;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == INDUCTOR) {
            total_inductance += circuit->components[i].value;
        }
    }
    return total_inductance;
}

void simulate_circuit(const Circuit *circuit) {
    double total_resistance = calculate_total_resistance(circuit);
    double total_capacitance = calculate_capacitance(circuit);
    double total_inductance = calculate_inductance(circuit);
    
    printf("\nSimulation Results:\n");
    printf("Total Resistance: %.2f Ohms\n", total_resistance);
    printf("Total Capacitance: %.2f Farads\n", total_capacitance);
    printf("Total Inductance: %.2f Henries\n", total_inductance);
}

int main() {
    Circuit circuit;
    circuit.count = 0;

    add_component(&circuit, "R1", RESISTOR, 100.0);
    add_component(&circuit, "C1", CAPACITOR, 0.001);
    add_component(&circuit, "L1", INDUCTOR, 0.5);
    add_component(&circuit, "V1", VOLTAGE_SOURCE, 12.0);
    add_component(&circuit, "I1", CURRENT_SOURCE, 0.01);

    display_circuit(&circuit);
    simulate_circuit(&circuit);

    return 0;
}