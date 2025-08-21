//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_COMPONENTS 100
#define MAX_NAME_LENGTH 30

typedef enum { RESISTOR, CAPACITOR, INDUCTOR } ComponentType;

typedef struct {
    char name[MAX_NAME_LENGTH];
    ComponentType type;
    double value; // either resistance in ohms, capacitance in farads, or inductance in henrys
} CircuitComponent;

typedef struct {
    CircuitComponent components[MAX_COMPONENTS];
    int component_count;
} Circuit;

void init_circuit(Circuit *circuit) {
    circuit->component_count = 0;
}

int add_component(Circuit *circuit, const char *name, ComponentType type, double value) {
    if (circuit->component_count >= MAX_COMPONENTS) {
        printf("Cannot add more components, maximum reached!\n");
        return 0;
    }
    
    strncpy(circuit->components[circuit->component_count].name, name, MAX_NAME_LENGTH);
    circuit->components[circuit->component_count].type = type;
    circuit->components[circuit->component_count].value = value;
    circuit->component_count++;
    
    return 1;
}

void print_circuit(const Circuit *circuit) {
    printf("Circuit components:\n");
    for (int i = 0; i < circuit->component_count; i++) {
        switch (circuit->components[i].type) {
            case RESISTOR:
                printf("Resistor: %s, Value: %.2f Ω\n", 
                       circuit->components[i].name, 
                       circuit->components[i].value);
                break;
            case CAPACITOR:
                printf("Capacitor: %s, Value: %.2f F\n", 
                       circuit->components[i].name, 
                       circuit->components[i].value);
                break;
            case INDUCTOR:
                printf("Inductor: %s, Value: %.2f H\n", 
                       circuit->components[i].name, 
                       circuit->components[i].value);
                break;
        }
    }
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

double calculate_total_capacitance(const Circuit *circuit) {
    double total_capacitance = 0.0;
    for (int i = 0; i < circuit->component_count; i++) {
        if (circuit->components[i].type == CAPACITOR) {
            total_capacitance += circuit->components[i].value;
        }
    }
    return total_capacitance;
}

double calculate_total_inductance(const Circuit *circuit) {
    double total_inductance = 0.0;
    for (int i = 0; i < circuit->component_count; i++) {
        if (circuit->components[i].type == INDUCTOR) {
            total_inductance += circuit->components[i].value;
        }
    }
    return total_inductance;
}

int main() {
    Circuit myCircuit;
    init_circuit(&myCircuit);
    
    add_component(&myCircuit, "R1", RESISTOR, 100.0);
    add_component(&myCircuit, "C1", CAPACITOR, 0.0001);
    add_component(&myCircuit, "L1", INDUCTOR, 0.002);
    add_component(&myCircuit, "R2", RESISTOR, 220.0);
    
    print_circuit(&myCircuit);
    
    double total_resistance = calculate_total_resistance(&myCircuit);
    double total_capacitance = calculate_total_capacitance(&myCircuit);
    double total_inductance = calculate_total_inductance(&myCircuit);
    
    printf("Total Resistance: %.2f Ω\n", total_resistance);
    printf("Total Capacitance: %.6f F\n", total_capacitance);
    printf("Total Inductance: %.3f H\n", total_inductance);
    
    return 0;
}