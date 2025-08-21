//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_COMPONENTS 100
#define MAX_NAME_LENGTH 20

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
    double value; // ohms, farads, henrys, volts, or amps
} Component;

typedef struct {
    Component components[MAX_COMPONENTS];
    int component_count;
} Circuit;

void add_component(Circuit *circuit, const char *name, ComponentType type, double value) {
    if (circuit->component_count < MAX_COMPONENTS) {
        strncpy(circuit->components[circuit->component_count].name, name, MAX_NAME_LENGTH);
        circuit->components[circuit->component_count].type = type;
        circuit->components[circuit->component_count].value = value;
        circuit->component_count++;
    } else {
        printf("Error: Circuit is full. Cannot add more components.\n");
    }
}

void display_circuit(const Circuit *circuit) {
    printf("=== Circuit Components ===\n");
    for (int i = 0; i < circuit->component_count; i++) {
        const Component *comp = &circuit->components[i];
        const char *type_str;
        switch (comp->type) {
            case RESISTOR: type_str = "Resistor"; break;
            case CAPACITOR: type_str = "Capacitor"; break;
            case INDUCTOR: type_str = "Inductor"; break;
            case VOLTAGE_SOURCE: type_str = "Voltage Source"; break;
            case CURRENT_SOURCE: type_str = "Current Source"; break;
            default: type_str = "Unknown"; break;
        }
        printf("%s: %s (%.2f)\n", type_str, comp->name, comp->value);
    }
    printf("=========================\n");
}

double calculate_total_resistance(const Circuit *circuit) {
    double total_resistance = 0.0;
    for (int i = 0; i < circuit->component_count; i++) {
        if (circuit->components[i].type == RESISTOR) {
            total_resistance += circuit->components[i].value;
        }
    }
    return total_resistance;
}

void simulate_circuit(const Circuit *circuit) {
    double total_resistance = calculate_total_resistance(circuit);
    printf("Total Resistance: %.2f Ohms\n", total_resistance);

    for (int i = 0; i < circuit->component_count; i++) {
        if (circuit->components[i].type == VOLTAGE_SOURCE) {
            printf("Voltage Source %s: %.2f V\n", circuit->components[i].name, circuit->components[i].value);
        }
        
        if (circuit->components[i].type == CURRENT_SOURCE) {
            printf("Current Source %s: %.2f A\n", circuit->components[i].name, circuit->components[i].value);
        }
    }
}

double calculate_impedance(const Circuit *circuit) {
    double total_impedance = 0.0;
    for (int i = 0; i < circuit->component_count; i++) {
        const Component *comp = &circuit->components[i];
        if (comp->type == CAPACITOR) {
            total_impedance += (1.0 / (2 * M_PI * 50 * comp->value)); // Assuming 50Hz for calculation
        } else if (comp->type == INDUCTOR) {
            total_impedance += (2 * M_PI * 50 * comp->value);
        }
    }
    return total_impedance; 
}

int main() {
    Circuit circuit = { .component_count = 0 };
    
    add_component(&circuit, "R1", RESISTOR, 100.0);
    add_component(&circuit, "C1", CAPACITOR, 0.00001);
    add_component(&circuit, "L1", INDUCTOR, 0.01);
    add_component(&circuit, "V1", VOLTAGE_SOURCE, 5.0);
    add_component(&circuit, "I1", CURRENT_SOURCE, 0.1);
    
    display_circuit(&circuit);
    simulate_circuit(&circuit);

    double total_impedance = calculate_impedance(&circuit);
    printf("Total Impedance: %.4f Ohms\n", total_impedance);

    return 0;
}