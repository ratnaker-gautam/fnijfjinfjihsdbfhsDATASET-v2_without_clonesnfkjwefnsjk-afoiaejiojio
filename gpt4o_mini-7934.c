//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_COMPONENTS 50

typedef struct {
    char type[10];
    double value;
    char name[10];
} Component;

typedef struct {
    Component components[MAX_COMPONENTS];
    int count;
} Circuit;

void add_component(Circuit *circuit, const char *type, double value, const char *name) {
    if (circuit->count < MAX_COMPONENTS) {
        strcpy(circuit->components[circuit->count].type, type);
        circuit->components[circuit->count].value = value;
        strcpy(circuit->components[circuit->count].name, name);
        circuit->count++;
    } else {
        printf("Cannot add more components, maximum limit reached.\n");
    }
}

double calculate_resistance(Circuit *circuit) {
    double total_resistance = 0.0;
    for (int i = 0; i < circuit->count; i++) {
        if (strcmp(circuit->components[i].type, "R") == 0) {
            total_resistance += circuit->components[i].value;
        }
    }
    return total_resistance;
}

double calculate_capacitance(Circuit *circuit) {
    double total_capacitance = 0.0;
    for (int i = 0; i < circuit->count; i++) {
        if (strcmp(circuit->components[i].type, "C") == 0) {
            total_capacitance += circuit->components[i].value;
        }
    }
    return total_capacitance;
}

double calculate_inductance(Circuit *circuit) {
    double total_inductance = 0.0;
    for (int i = 0; i < circuit->count; i++) {
        if (strcmp(circuit->components[i].type, "L") == 0) {
            total_inductance += circuit->components[i].value;
        }
    }
    return total_inductance;
}

void print_circuit(Circuit *circuit) {
    printf("Circuit components:\n");
    for (int i = 0; i < circuit->count; i++) {
        printf("%s (%s): %.2f\n", circuit->components[i].name, 
               circuit->components[i].type, 
               circuit->components[i].value);
    }
}

void simulate_circuit(Circuit *circuit) {
    double total_resistance = calculate_resistance(circuit);
    double total_capacitance = calculate_capacitance(circuit);
    double total_inductance = calculate_inductance(circuit);

    printf("\n--- Circuit Simulation Results ---\n");
    printf("Total Resistance: %.2f ohms\n", total_resistance);
    printf("Total Capacitance: %.2f farads\n", total_capacitance);
    printf("Total Inductance: %.2f henrys\n", total_inductance);

    if (total_capacitance > 0) {
        double cutoff_frequency = 1 / (2 * M_PI * sqrt(total_capacitance * total_inductance));
        printf("Cutoff Frequency: %.2f Hz\n", cutoff_frequency);
    } else {
        printf("No capacitors in the circuit.\n");
    }
}

int main() {
    Circuit circuit;
    circuit.count = 0;

    add_component(&circuit, "R", 100.0, "R1");
    add_component(&circuit, "C", 0.000001, "C1");
    add_component(&circuit, "L", 0.01, "L1");
    add_component(&circuit, "R", 200.0, "R2");
    add_component(&circuit, "C", 0.000002, "C2");

    print_circuit(&circuit);
    simulate_circuit(&circuit);

    return 0;
}