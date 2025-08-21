//GEMINI-pro DATASET v1.0 Category: Classical Circuit Simulator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_COMPONENTS 100
#define MAX_NETS 100

typedef enum {
    RESISTOR,
    CAPACITOR,
    INDUCTOR,
    VOLTAGE_SOURCE,
    CURRENT_SOURCE
} component_type;

typedef struct {
    component_type type;
    int id;
    double value;
    int net1;
    int net2;
} component;

typedef struct {
    int id;
    double voltage;
} net;

component components[MAX_COMPONENTS];
net nets[MAX_NETS];

int num_components = 0;
int num_nets = 0;

void add_component(component_type type, int id, double value, int net1, int net2) {
    if (num_components >= MAX_COMPONENTS) {
        fprintf(stderr, "Error: Too many components\n");
        exit(EXIT_FAILURE);
    }

    components[num_components].type = type;
    components[num_components].id = id;
    components[num_components].value = value;
    components[num_components].net1 = net1;
    components[num_components].net2 = net2;

    num_components++;
}

void add_net(int id, double voltage) {
    if (num_nets >= MAX_NETS) {
        fprintf(stderr, "Error: Too many nets\n");
        exit(EXIT_FAILURE);
    }

    nets[num_nets].id = id;
    nets[num_nets].voltage = voltage;

    num_nets++;
}

void print_circuit() {
    printf("Circuit:\n");
    for (int i = 0; i < num_components; i++) {
        switch (components[i].type) {
        case RESISTOR:
            printf("Resistor %d: %f ohms, net %d to net %d\n",
                   components[i].id, components[i].value, components[i].net1, components[i].net2);
            break;
        case CAPACITOR:
            printf("Capacitor %d: %f farads, net %d to net %d\n",
                   components[i].id, components[i].value, components[i].net1, components[i].net2);
            break;
        case INDUCTOR:
            printf("Inductor %d: %f henrys, net %d to net %d\n",
                   components[i].id, components[i].value, components[i].net1, components[i].net2);
            break;
        case VOLTAGE_SOURCE:
            printf("Voltage source %d: %f volts, net %d to net %d\n",
                   components[i].id, components[i].value, components[i].net1, components[i].net2);
            break;
        case CURRENT_SOURCE:
            printf("Current source %d: %f amps, net %d to net %d\n",
                   components[i].id, components[i].value, components[i].net1, components[i].net2);
            break;
        }
    }

    printf("Nets:\n");
    for (int i = 0; i < num_nets; i++) {
        printf("Net %d: %f volts\n", nets[i].id, nets[i].voltage);
    }
}

int main() {
    // Add some components to the circuit
    add_component(RESISTOR, 1, 1000, 0, 1);
    add_component(CAPACITOR, 2, 1e-6, 1, 2);
    add_component(INDUCTOR, 3, 1e-3, 2, 3);
    add_component(VOLTAGE_SOURCE, 4, 10, 0, 3);
    add_component(CURRENT_SOURCE, 5, 1e-3, 1, 3);

    // Add some nets to the circuit
    add_net(0, 0);
    add_net(1, 0);
    add_net(2, 0);
    add_net(3, 0);

    // Print the circuit
    print_circuit();

    return EXIT_SUCCESS;
}