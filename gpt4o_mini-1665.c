//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

typedef struct {
    double resistance; // in Ohms
} Resistor;

typedef struct {
    double capacitance; // in Farads
} Capacitor;

typedef struct {
    double inductance; // in Henrys
} Inductor;

typedef struct {
    Resistor *r1;
    Resistor *r2;
    Capacitor *c1;
    Inductor *l1;
} Circuit;

double calculate_total_resistance(Circuit *circuit) {
    if (circuit->r1 && circuit->r2) {
        return (circuit->r1->resistance + circuit->r2->resistance);
    }
    return -1; // Indicating that at least one resistor is missing
}

double calculate_impedance(Circuit *circuit, double frequency) {
    double resistance = calculate_total_resistance(circuit);
    if (resistance < 0) {
        printf("Error: Missing resistor.\n");
        return -1;
    }
    
    double reactance_c = circuit->c1 ? (1 / (2 * M_PI * frequency * circuit->c1->capacitance)) : 0;
    double reactance_l = circuit->l1 ? (2 * M_PI * frequency * circuit->l1->inductance) : 0;
    
    double impedance = sqrt(pow(resistance, 2) + pow(reactance_l - reactance_c, 2));
    
    return impedance;
}

void display_circuit_info(Circuit *circuit) {
    printf("Circuit Info:\n");
    if (circuit->r1) {
        printf("Resistor 1: %.2f Ohms\n", circuit->r1->resistance);
    }
    if (circuit->r2) {
        printf("Resistor 2: %.2f Ohms\n", circuit->r2->resistance);
    }
    if (circuit->c1) {
        printf("Capacitor: %.6f F\n", circuit->c1->capacitance);
    }
    if (circuit->l1) {
        printf("Inductor: %.6f H\n", circuit->l1->inductance);
    }
}

void free_circuit(Circuit *circuit) {
    if (circuit->r1) {
        free(circuit->r1);
    }
    if (circuit->r2) {
        free(circuit->r2);
    }
    if (circuit->c1) {
        free(circuit->c1);
    }
    if (circuit->l1) {
        free(circuit->l1);
    }
    free(circuit);
}

int main() {
    Circuit *circuit = (Circuit *)malloc(sizeof(Circuit));
    circuit->r1 = (Resistor *)malloc(sizeof(Resistor));
    circuit->r2 = (Resistor *)malloc(sizeof(Resistor));
    circuit->c1 = (Capacitor *)malloc(sizeof(Capacitor));
    circuit->l1 = (Inductor *)malloc(sizeof(Inductor));
    
    circuit->r1->resistance = 100.0; // 100 Ohms
    circuit->r2->resistance = 200.0; // 200 Ohms
    circuit->c1->capacitance = 1e-6; // 1 uF
    circuit->l1->inductance = 0.01; // 10 mH

    double frequency = 1000.0; // 1 kHz

    display_circuit_info(circuit);
    
    double total_resistance = calculate_total_resistance(circuit);
    printf("Total Resistance: %.2f Ohms\n", total_resistance);

    double impedance = calculate_impedance(circuit, frequency);
    printf("Impedance at %.1f Hz: %.2f Ohms\n", frequency, impedance);

    free_circuit(circuit);
    
    return 0;
}