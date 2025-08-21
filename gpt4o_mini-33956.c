//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_COMPONENTS 100

typedef enum { RESISTOR, CAPACITOR, INDUCTOR, VOLTAGE_SOURCE } ComponentType;

typedef struct {
    ComponentType type;
    char name[10];
    double value; // Ohms for resistor, Farads for capacitor, Henries for inductor, Volts for voltage source
} Component;

typedef struct {
    Component components[MAX_COMPONENTS];
    int count;
} Circuit;

void add_component(Circuit* circuit, ComponentType type, const char* name, double value) {
    if (circuit->count >= MAX_COMPONENTS) {
        printf("Maximum component limit reached.\n");
        return;
    }
    circuit->components[circuit->count].type = type;
    snprintf(circuit->components[circuit->count].name, 10, "%s", name);
    circuit->components[circuit->count].value = value;
    circuit->count++;
}

void display_circuit(const Circuit* circuit) {
    printf("Circuit Components:\n");
    for (int i = 0; i < circuit->count; i++) {
        switch (circuit->components[i].type) {
            case RESISTOR:
                printf("%s: Resistor, R = %.2f Ohms\n", circuit->components[i].name, circuit->components[i].value);
                break;
            case CAPACITOR:
                printf("%s: Capacitor, C = %.2f Farads\n", circuit->components[i].name, circuit->components[i].value);
                break;
            case INDUCTOR:
                printf("%s: Inductor, L = %.2f Henries\n", circuit->components[i].name, circuit->components[i].value);
                break;
            case VOLTAGE_SOURCE:
                printf("%s: Voltage Source, V = %.2f Volts\n", circuit->components[i].name, circuit->components[i].value);
                break;
        }
    }
}

double calculate_total_resistance(const Circuit* circuit) {
    double total = 0.0;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == RESISTOR) {
            total += circuit->components[i].value;
        }
    }
    return total;
}

double calculate_total_capacitance(const Circuit* circuit) {
    double total = 0.0;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == CAPACITOR) {
            total += circuit->components[i].value;
        }
    }
    return total;
}

double calculate_total_inductance(const Circuit* circuit) {
    double total = 0.0;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == INDUCTOR) {
            total += circuit->components[i].value;
        }
    }
    return total;
}

void run_simulation(const Circuit* circuit) {
    double total_resistance = calculate_total_resistance(circuit);
    double total_capacitance = calculate_total_capacitance(circuit);
    double total_inductance = calculate_total_inductance(circuit);
    
    printf("\nSimulation Results:\n");
    printf("Total Resistance: %.2f Ohms\n", total_resistance);
    printf("Total Capacitance: %.2f Farads\n", total_capacitance);
    printf("Total Inductance: %.2f Henries\n", total_inductance);
}

int main() {
    Circuit circuit = { .count = 0 };

    add_component(&circuit, RESISTOR, "R1", 100.0);
    add_component(&circuit, CAPACITOR, "C1", 0.001);
    add_component(&circuit, INDUCTOR, "L1", 0.01);
    add_component(&circuit, VOLTAGE_SOURCE, "V1", 5.0);
    add_component(&circuit, RESISTOR, "R2", 220.0);
    add_component(&circuit, CAPACITOR, "C2", 0.00047);

    display_circuit(&circuit);
    run_simulation(&circuit);

    return 0;
}