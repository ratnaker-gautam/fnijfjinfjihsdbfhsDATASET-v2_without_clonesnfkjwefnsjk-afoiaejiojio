//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_COMPONENTS 100

typedef struct {
    char type; // 'R' for resistor, 'C' for capacitor, 'L' for inductor
    double value;
    double voltage;
    double current;
} Component;

typedef struct {
    Component components[MAX_COMPONENTS];
    int component_count;
} Circuit;

void add_component(Circuit *circuit, char type, double value) {
    if (circuit->component_count >= MAX_COMPONENTS) {
        printf("Circuit has reached maximum component limit.\n");
        return;
    }
    circuit->components[circuit->component_count].type = type;
    circuit->components[circuit->component_count].value = value;
    circuit->components[circuit->component_count].voltage = 0;
    circuit->components[circuit->component_count].current = 0;
    circuit->component_count++;
}

void calculate_current(Circuit *circuit, double source_voltage) {
    double total_resistance = 0;
    double total_capacitance = 0;
    
    for (int i = 0; i < circuit->component_count; i++) {
        if (circuit->components[i].type == 'R') {
            total_resistance += circuit->components[i].value;
        } else if (circuit->components[i].type == 'C') {
            total_capacitance += circuit->components[i].value;
        }
    }
    
    double total_current = source_voltage / total_resistance;
    
    for (int i = 0; i < circuit->component_count; i++) {
        if (circuit->components[i].type == 'R') {
            circuit->components[i].current = total_current;
            circuit->components[i].voltage = circuit->components[i].current * circuit->components[i].value;
        } else if (circuit->components[i].type == 'C') {
            circuit->components[i].current = source_voltage / circuit->components[i].value; // Simplified calculation
            circuit->components[i].voltage = source_voltage;
        }
    }
}

void display_circuit(Circuit *circuit) {
    printf("Circuit Components:\n");
    for (int i = 0; i < circuit->component_count; i++) {
        printf("Component %d: Type = %c, Value = %.2f, Voltage = %.2f, Current = %.2f\n", 
               i + 1, 
               circuit->components[i].type, 
               circuit->components[i].value, 
               circuit->components[i].voltage, 
               circuit->components[i].current);
    }
}

int main() {
    Circuit circuit;
    circuit.component_count = 0;

    add_component(&circuit, 'R', 100.0); // Resistor of 100 ohms
    add_component(&circuit, 'C', 0.001); // Capacitor of 1000 microfarads
    add_component(&circuit, 'R', 220.0); // Resistor of 220 ohms

    double source_voltage = 10.0; // Source voltage of 10 volts
    calculate_current(&circuit, source_voltage);
    
    display_circuit(&circuit);
    
    return 0;
}