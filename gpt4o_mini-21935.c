//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_COMPONENTS 100
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    double resistance; // ohms
    double voltage;    // volts
    double current;    // amps
} Resistor;

typedef struct {
    Resistor components[MAX_COMPONENTS];
    int count;
} Circuit;

void add_resistor(Circuit *circuit, const char *name, double voltage, double resistance) {
    if (circuit->count >= MAX_COMPONENTS) {
        printf("Circuit is full! Cannot add more resistors.\n");
        return;
    }
    strcpy(circuit->components[circuit->count].name, name);
    circuit->components[circuit->count].voltage = voltage;
    circuit->components[circuit->count].resistance = resistance;
    circuit->components[circuit->count].current = voltage / resistance; // Ohm's Law
    circuit->count++;
    printf("Added Resistor: %s | Voltage: %.2fV | Resistance: %.2fΩ | Current: %.2fA\n",
           name, voltage, resistance, circuit->components[circuit->count - 1].current);
}

void display_circuit(const Circuit *circuit) {
    printf("\n***** Circuit Components *****\n");
    for (int i = 0; i < circuit->count; i++) {
        const Resistor *r = &circuit->components[i];
        printf("Resistor %s: Voltage: %.2fV, Resistance: %.2fΩ, Current: %.2fA\n",
               r->name, r->voltage, r->resistance, r->current);
    }
    printf("****************************\n");
}

double total_resistance(const Circuit *circuit) {
    double total = 0.0;
    for (int i = 0; i < circuit->count; i++) {
        total += circuit->components[i].resistance;
    }
    return total;
}

double total_voltage(const Circuit *circuit) {
    double total = 0.0;
    for (int i = 0; i < circuit->count; i++) {
        total += circuit->components[i].voltage;
    }
    return total;
}

double calculate_total_current(const Circuit *circuit) {
    return total_voltage(circuit) / total_resistance(circuit);
}

void simulate_circuit(const Circuit *circuit) {
    display_circuit(circuit);
    printf("Calculated Total Resistance: %.2fΩ\n", total_resistance(circuit));
    printf("Calculated Total Voltage: %.2fV\n", total_voltage(circuit));
    printf("Calculated Total Current: %.2fA\n\n", calculate_total_current(circuit));
}

int main() {
    Circuit circuit = { .count = 0 };

    add_resistor(&circuit, "R1", 12.0, 4.0);
    add_resistor(&circuit, "R2", 12.0, 8.0);
    add_resistor(&circuit, "R3", 12.0, 2.0);

    simulate_circuit(&circuit);

    add_resistor(&circuit, "R4", 12.0, 10.0);
    simulate_circuit(&circuit);

    // Adding maximum resistors to test overflow handling
    for (int i = 0; i < 100; i++) {
        char name[MAX_NAME_LENGTH];
        snprintf(name, sizeof(name), "R%d", i + 5);
        add_resistor(&circuit, name, 12.0, (double)(i + 1));
    }
    
    display_circuit(&circuit);
    return 0;
}