//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_COMPONENTS 100

typedef struct {
    char type[10]; // Component type (e.g., resistor, capacitor, inductor)
    double value;  // Component value (Ohms, Farads, Henries)
    double voltage; // Voltage across the component
    double current; // Current through the component
} CircuitComponent;

typedef struct {
    CircuitComponent components[MAX_COMPONENTS];
    int count;
} Circuit;

// Function prototypes
void add_component(Circuit *circuit, const char *type, double value);
void calculate_current_voltages(Circuit *circuit);
void display_circuit(const Circuit *circuit);

int main() {
    Circuit circuit;
    circuit.count = 0;

    add_component(&circuit, "resistor", 100); // 100 Ohm resistor
    add_component(&circuit, "capacitor", 0.001); // 1 mF capacitor
    add_component(&circuit, "inductor", 0.2); // 0.2 H inductor

    calculate_current_voltages(&circuit);
    display_circuit(&circuit);

    return 0;
}

void add_component(Circuit *circuit, const char *type, double value) {
    if (circuit->count < MAX_COMPONENTS) {
        strcpy(circuit->components[circuit->count].type, type);
        circuit->components[circuit->count].value = value;
        circuit->components[circuit->count].voltage = 0.0;
        circuit->components[circuit->count].current = 0.0;
        circuit->count++;
    } else {
        printf("Maximum component limit reached!\n");
    }
}

void calculate_current_voltages(Circuit *circuit) {
    if (circuit->count == 0) {
        printf("No components in the circuit to calculate!\n");
        return;
    }

    double total_resistance = 0.0;
    double total_capacitance = 0.0;
    double total_inductance = 0.0;

    for (int i = 0; i < circuit->count; i++) {
        if (strcmp(circuit->components[i].type, "resistor") == 0) {
            total_resistance += circuit->components[i].value;
        } else if (strcmp(circuit->components[i].type, "capacitor") == 0) {
            total_capacitance += circuit->components[i].value;
        } else if (strcmp(circuit->components[i].type, "inductor") == 0) {
            total_inductance += circuit->components[i].value;
        }
    }

    // Assuming a simple constant voltage source of 10V for calculation
    double source_voltage = 10.0;
    for (int i = 0; i < circuit->count; i++) {
        if (strcmp(circuit->components[i].type, "resistor") == 0) {
            circuit->components[i].voltage = source_voltage;
            circuit->components[i].current = source_voltage / circuit->components[i].value;
        } else if (strcmp(circuit->components[i].type, "capacitor") == 0) {
            // Current for capacitor = C * dV/dt; Assume dV/dt = 1V/s for simplicity
            circuit->components[i].voltage = 0.0; // Voltage on capacitor starts from 0
            circuit->components[i].current = circuit->components[i].value * 1; // C*1
        } else if (strcmp(circuit->components[i].type, "inductor") == 0) {
            // Current for inductor = V/R; Assume voltage across inductor is 5V
            circuit->components[i].voltage = 5.0;
            circuit->components[i].current = circuit->components[i].voltage / circuit->components[i].value;
        }
    }
}

void display_circuit(const Circuit *circuit) {
    printf("\nCircuit Components:\n");
    printf("-------------------------------------------------\n");
    for (int i = 0; i < circuit->count; i++) {
        printf("Component %d: Type = %s, Value = %.3f, Voltage = %.3f, Current = %.3f\n",
               i + 1,
               circuit->components[i].type,
               circuit->components[i].value,
               circuit->components[i].voltage,
               circuit->components[i].current);
    }
    printf("-------------------------------------------------\n");
}