//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_COMPONENTS 50
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    double value; // Resistance in Ohms or Capacitance in Farads
    char type; // 'R' for Resistor, 'C' for Capacitor
} Component;

typedef struct {
    Component components[MAX_COMPONENTS];
    int count;
} Circuit;

void add_component(Circuit *circuit, char *name, double value, char type) {
    if (circuit->count < MAX_COMPONENTS) {
        Component new_component;
        strncpy(new_component.name, name, MAX_NAME_LENGTH);
        new_component.value = value;
        new_component.type = type;
        circuit->components[circuit->count++] = new_component;
        printf("Added: %s - Type: %c, Value: %.2f\n", new_component.name, new_component.type, new_component.value);
    } else {
        printf("Circuit full! Cannot add more components.\n");
    }
}

double calculate_total_resistance(Circuit *circuit) {
    double total_resistance = 0.0;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == 'R') {
            total_resistance += circuit->components[i].value;
        }
    }
    return total_resistance;
}

double calculate_total_capacitance(Circuit *circuit) {
    double total_capacitance = 0.0;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == 'C') {
            total_capacitance += circuit->components[i].value;
        }
    }
    return total_capacitance;
}

void display_circuit(Circuit *circuit) {
    printf("\nCurrent Circuit Components:\n");
    for (int i = 0; i < circuit->count; i++) {
        printf("Component %d: Name: %s, Type: %c, Value: %.2f\n", i + 1, 
               circuit->components[i].name, 
               circuit->components[i].type, 
               circuit->components[i].value);
    }
    printf("Total Resistance: %.2f Ohms\n", calculate_total_resistance(circuit));
    printf("Total Capacitance: %.2f Farads\n", calculate_total_capacitance(circuit));
}

int main() {
    Circuit my_circuit;
    my_circuit.count = 0;

    add_component(&my_circuit, "R1", 100.0, 'R');
    add_component(&my_circuit, "R2", 200.0, 'R');
    add_component(&my_circuit, "C1", 0.000001, 'C');
    add_component(&my_circuit, "C2", 0.000005, 'C');

    display_circuit(&my_circuit);

    add_component(&my_circuit, "R3", 50.0, 'R');
    add_component(&my_circuit, "C3", 0.00001, 'C');
    
    display_circuit(&my_circuit);

    return 0;
}