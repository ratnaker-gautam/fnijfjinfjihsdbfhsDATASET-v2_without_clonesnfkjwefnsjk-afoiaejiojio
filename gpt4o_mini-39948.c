//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_COMPONENTS 100
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    double value;
} Component;

typedef struct {
    Component components[MAX_COMPONENTS];
    int num_components;
} Circuit;

void initialize_circuit(Circuit *circuit) {
    circuit->num_components = 0;
}

void add_resistor(Circuit *circuit, const char *name, double resistance) {
    if (circuit->num_components < MAX_COMPONENTS) {
        strcpy(circuit->components[circuit->num_components].name, name);
        circuit->components[circuit->num_components].value = resistance;
        circuit->num_components++;
    } else {
        printf("Circuit is full! Cannot add more components.\n");
    }
}

void add_capacitor(Circuit *circuit, const char *name, double capacitance) {
    if (circuit->num_components < MAX_COMPONENTS) {
        strcpy(circuit->components[circuit->num_components].name, name);
        circuit->components[circuit->num_components].value = capacitance;
        circuit->num_components++;
    } else {
        printf("Circuit is full! Cannot add more components.\n");
    }
}

void print_circuit(const Circuit *circuit) {
    printf("Circuit contains %d components:\n", circuit->num_components);
    for (int i = 0; i < circuit->num_components; i++) {
        printf("%s: %.2f\n", circuit->components[i].name, circuit->components[i].value);
    }
}

double calculate_total_resistance(const Circuit *circuit) {
    double total_resistance = 0;
    for (int i = 0; i < circuit->num_components; i++) {
        total_resistance += circuit->components[i].value; // Assuming series connection
    }
    return total_resistance;
}

double calculate_total_capacitance(const Circuit *circuit) {
    double total_capacitance = 0;
    for (int i = 0; i < circuit->num_components; i++) {
        total_capacitance += circuit->components[i].value; // Assuming parallel connection
    }
    return total_capacitance;
}

double calculate_time_constant(const Circuit *circuit) {
    if (circuit->num_components < 2) {
        printf("Circuit must contain at least one resistor and one capacitor for time constant calculation.\n");
        return -1.0;
    }

    double resistance = calculate_total_resistance(circuit);
    double capacitance = calculate_total_capacitance(circuit);
    
    return resistance * capacitance;
}

void simulate_circuit(const Circuit *circuit) {
    double time_constant = calculate_time_constant(circuit);
    if (time_constant < 0) return;

    printf("Time Constant (τ) = %.2f seconds\n", time_constant);
    printf("Simulation of circuit over time:\n");

    for (double time = 0; time <= 5 * time_constant; time += time_constant / 10) {
        double voltage = 1.0 * (1 - exp(-time / time_constant)); // Charging equation
        printf("Time: %.2f s, Voltage: %.2f V\n", time, voltage);
    }
}

int main() {
    Circuit myCircuit;
    initialize_circuit(&myCircuit);

    add_resistor(&myCircuit, "R1", 1000); // 1k ohm
    add_capacitor(&myCircuit, "C1", 0.000001); // 1μF

    print_circuit(&myCircuit);

    simulate_circuit(&myCircuit);

    return 0;
}