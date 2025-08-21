//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_COMPONENTS 100
#define MAX_CONNECTIONS 200

typedef enum {
    RESISTOR,
    CAPACITOR,
    INDUCTOR,
    VOLTAGE_SOURCE,
    CURRENT_SOURCE
} ComponentType;

typedef struct {
    ComponentType type;
    char name[10];
    double value; // For resistors: Ohms, capacitors: Farads, inductors: Henrys, voltage/current sources: Volts or Amps
} Component;

typedef struct {
    int src; // Source component index
    int dest; // Destination component index
    double weight; // resistance/capacitance
} Connection;

Component components[MAX_COMPONENTS];
Connection connections[MAX_CONNECTIONS];
int num_components = 0;
int num_connections = 0;

void add_component(ComponentType type, const char* name, double value) {
    if (num_components >= MAX_COMPONENTS) {
        printf("Maximum component limit reached.\n");
        return;
    }
    components[num_components].type = type;
    snprintf(components[num_components].name, sizeof(components[num_components].name), "%s", name);
    components[num_components].value = value;
    num_components++;
}

void add_connection(int src, int dest, double weight) {
    if (num_connections >= MAX_CONNECTIONS) {
        printf("Maximum connection limit reached.\n");
        return;
    }
    connections[num_connections].src = src;
    connections[num_connections].dest = dest;
    connections[num_connections].weight = weight;
    num_connections++;
}

void simulate_circuit() {
    printf("Simulating Circuit...\n");
    for (int i = 0; i < num_connections; i++) {
        Component src_comp = components[connections[i].src];
        Component dest_comp = components[connections[i].dest];
        
        if (src_comp.type == VOLTAGE_SOURCE) {
            printf("Voltage from %s to %s: %.2f V\n", 
                   src_comp.name, dest_comp.name, src_comp.value);
        } else if (src_comp.type == RESISTOR && dest_comp.type == CURRENT_SOURCE) {
            double current = src_comp.value / connections[i].weight;
            printf("Current flow from %s to %s: %.2f A\n", 
                   src_comp.name, dest_comp.name, current);
        }
        // Additional cases can be implemented here for other components
    }
}

int main() {
    // Adding components
    add_component(VOLTAGE_SOURCE, "V1", 12.0);    // Voltage source
    add_component(RESISTOR, "R1", 1000.0);        // Resistor
    add_component(CAPACITOR, "C1", 0.001);        // Capacitor
    add_component(CURRENT_SOURCE, "I1", 0.01);     // Current source

    // Adding connections between components
    add_connection(0, 1, 500.0);  // V1 to R1
    add_connection(1, 2, 0.001);   // R1 to C1
    add_connection(1, 3, 0.1);  // R1 to I1

    // Run the circuit simulation
    simulate_circuit();

    return 0;
}