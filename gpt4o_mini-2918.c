//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_COMPONENTS 100

typedef enum { RESISTOR, CAPACITOR, INDUCTOR, VOLTAGE_SOURCE, CURRENT_SOURCE } ComponentType;

typedef struct {
    ComponentType type;
    char name[20];
    double value;
    double voltage;
    double current;
} Component;

typedef struct {
    Component components[MAX_COMPONENTS];
    int component_count;
} Circuit;

void add_resistor(Circuit *circuit, const char *name, double resistance) {
    if (circuit->component_count < MAX_COMPONENTS) {
        circuit->components[circuit->component_count].type = RESISTOR;
        snprintf(circuit->components[circuit->component_count].name, sizeof(circuit->components[circuit->component_count].name), "%s", name);
        circuit->components[circuit->component_count].value = resistance;
        circuit->components[circuit->component_count].voltage = 0;
        circuit->components[circuit->component_count].current = 0;
        circuit->component_count++;
    } else {
        printf("Max components reached.\n");
    }
}

void add_capacitor(Circuit *circuit, const char *name, double capacitance) {
    if (circuit->component_count < MAX_COMPONENTS) {
        circuit->components[circuit->component_count].type = CAPACITOR;
        snprintf(circuit->components[circuit->component_count].name, sizeof(circuit->components[circuit->component_count].name), "%s", name);
        circuit->components[circuit->component_count].value = capacitance;
        circuit->components[circuit->component_count].voltage = 0;
        circuit->components[circuit->component_count].current = 0;
        circuit->component_count++;
    } else {
        printf("Max components reached.\n");
    }
}

void add_inductor(Circuit *circuit, const char *name, double inductance) {
    if (circuit->component_count < MAX_COMPONENTS) {
        circuit->components[circuit->component_count].type = INDUCTOR;
        snprintf(circuit->components[circuit->component_count].name, sizeof(circuit->components[circuit->component_count].name), "%s", name);
        circuit->components[circuit->component_count].value = inductance;
        circuit->components[circuit->component_count].voltage = 0;
        circuit->components[circuit->component_count].current = 0;
        circuit->component_count++;
    } else {
        printf("Max components reached.\n");
    }
}

void add_voltage_source(Circuit *circuit, const char *name, double voltage) {
    if (circuit->component_count < MAX_COMPONENTS) {
        circuit->components[circuit->component_count].type = VOLTAGE_SOURCE;
        snprintf(circuit->components[circuit->component_count].name, sizeof(circuit->components[circuit->component_count].name), "%s", name);
        circuit->components[circuit->component_count].value = voltage;
        circuit->components[circuit->component_count].current = 0;
        circuit->component_count++;
    } else {
        printf("Max components reached.\n");
    }
}

void add_current_source(Circuit *circuit, const char *name, double current) {
    if (circuit->component_count < MAX_COMPONENTS) {
        circuit->components[circuit->component_count].type = CURRENT_SOURCE;
        snprintf(circuit->components[circuit->component_count].name, sizeof(circuit->components[circuit->component_count].name), "%s", name);
        circuit->components[circuit->component_count].value = current;
        circuit->components[circuit->component_count].voltage = 0;
        circuit->component_count++;
    } else {
        printf("Max components reached.\n");
    }
}

void display_circuit(Circuit *circuit) {
    printf("\n--- Circuit Components ---\n");
    for (int i = 0; i < circuit->component_count; i++) {
        switch (circuit->components[i].type) {
            case RESISTOR:
                printf("Resistor %-10s: R = %.2f Ohm\n", circuit->components[i].name, circuit->components[i].value);
                break;
            case CAPACITOR:
                printf("Capacitor %-10s: C = %.2f F\n", circuit->components[i].name, circuit->components[i].value);
                break;
            case INDUCTOR:
                printf("Inductor %-10s: L = %.2f H\n", circuit->components[i].name, circuit->components[i].value);
                break;
            case VOLTAGE_SOURCE:
                printf("Voltage Sources %-10s: V = %.2f V\n", circuit->components[i].name, circuit->components[i].value);
                break;
            case CURRENT_SOURCE:
                printf("Current Source %-10s: I = %.2f A\n", circuit->components[i].name, circuit->components[i].value);
                break;
            default:
                break;
        }
    }
}

void simulate_circuit(Circuit *circuit) {
    for (int i = 0; i < circuit->component_count; i++) {
        switch (circuit->components[i].type) {
            case RESISTOR:
                // Simple Ohm's Law (V = IR) for test purposes
                circuit->components[i].current = circuit->components[i].voltage / circuit->components[i].value;
                break;
            case VOLTAGE_SOURCE:
                circuit->components[i].voltage = circuit->components[i].value;
                break;
            case CURRENT_SOURCE:
                circuit->components[i].current = circuit->components[i].value;
                break;
            case CAPACITOR:
            case INDUCTOR:
                circuit->components[i].voltage = 0; // Placeholder for a real simulation
                circuit->components[i].current = 0; // Placeholder for a real simulation
                break;
            default:
                break;
        }
    }
}

int main() {
    Circuit circuit = { .component_count = 0 };

    add_resistor(&circuit, "R1", 100);
    add_voltage_source(&circuit, "V1", 10);
    add_current_source(&circuit, "I1", 0.1);
    add_capacitor(&circuit, "C1", 0.001);
    add_inductor(&circuit, "L1", 0.01);

    display_circuit(&circuit);

    // Simulating circuit
    simulate_circuit(&circuit);

    printf("\n--- Simulation Results ---\n");
    display_circuit(&circuit);

    return 0;
}