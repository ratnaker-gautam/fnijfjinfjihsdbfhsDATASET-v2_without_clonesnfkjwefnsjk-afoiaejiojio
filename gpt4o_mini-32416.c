//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_COMPONENTS 100
#define MAX_CONNECTIONS 10

typedef enum { RESISTOR, CAPACITOR, INDUCTOR, NONE } ComponentType;

typedef struct {
    ComponentType type;
    char name[10];
    double value; // ohms, farads, or henrys
} Component;

typedef struct {
    int component1;
    int component2;
} Connection;

Component components[MAX_COMPONENTS];
Connection connections[MAX_CONNECTIONS];
int component_count = 0;
int connection_count = 0;

void add_component(ComponentType type, const char* name, double value) {
    if (component_count >= MAX_COMPONENTS) {
        printf("Error: Max components reached!\n");
        return;
    }
    components[component_count].type = type;
    snprintf(components[component_count].name, sizeof(components[component_count].name), "%s", name);
    components[component_count].value = value;
    component_count++;
}

void add_connection(int comp1, int comp2) {
    if (connection_count >= MAX_CONNECTIONS) {
        printf("Error: Max connections reached!\n");
        return;
    }
    connections[connection_count].component1 = comp1;
    connections[connection_count].component2 = comp2;
    connection_count++;
}

void display_circuit() {
    printf("Components in the circuit:\n");
    for (int i = 0; i < component_count; i++) {
        const char* type_str;
        switch (components[i].type) {
            case RESISTOR: type_str = "Resistor"; break;
            case CAPACITOR: type_str = "Capacitor"; break;
            case INDUCTOR: type_str = "Inductor"; break;
            default: type_str = "Unknown"; break;
        }
        printf("%d: %s (%s) - %.2f\n", i, type_str, components[i].name, components[i].value);
    }

    printf("\nConnections:\n");
    for (int i = 0; i < connection_count; i++) {
        printf("%s <-> %s\n", components[connections[i].component1].name, components[connections[i].component2].name);
    }
}

double calculate_total_resistance() {
    double total = 0;
    for (int i = 0; i < component_count; i++) {
        if (components[i].type == RESISTOR) {
            total += components[i].value; // Simple sum for series resistors
        }
    }
    return total;
}

void run_simulation() {
    printf("Running circuit simulation...\n");
    double total_resistance = calculate_total_resistance();
    printf("Total Resistance: %.2f ohms\n", total_resistance);
    // Further simulation calculations can be implemented here (e.g., voltage, current, etc.)
}

int main() {
    printf("Welcome to the Circuit Simulator!\n");

    add_component(RESISTOR, "R1", 100.0);
    add_component(CAPACITOR, "C1", 10e-6);
    add_component(INDUCTOR, "L1", 0.01);
    add_component(RESISTOR, "R2", 200.0);

    add_connection(0, 3); // R1 -> R2
    add_connection(1, 2); // C1 -> L1

    display_circuit();
    run_simulation();

    return 0;
}