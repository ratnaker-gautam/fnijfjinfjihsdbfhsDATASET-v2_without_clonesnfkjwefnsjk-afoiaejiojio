//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMPONENTS 100
#define MAX_CONNECTIONS 10
#define NAME_LENGTH 20

typedef enum {
    RESISTOR,
    CAPACITOR,
    VOLTAGE_SOURCE
} ComponentType;

typedef struct {
    char name[NAME_LENGTH];
    ComponentType type;
    double value; // ohms for resistor, farads for capacitor, volts for voltage source
    int connections[MAX_CONNECTIONS];
    int num_connections;
} Component;

typedef struct {
    Component components[MAX_COMPONENTS];
    int num_components;
} Circuit;

void initialize_circuit(Circuit *circuit) {
    circuit->num_components = 0;
}

void add_component(Circuit *circuit, const char *name, ComponentType type, double value) {
    if (circuit->num_components < MAX_COMPONENTS) {
        Component *comp = &circuit->components[circuit->num_components++];
        strncpy(comp->name, name, NAME_LENGTH);
        comp->type = type;
        comp->value = value;
        comp->num_connections = 0;
    } else {
        fprintf(stderr, "Maximum number of components reached.\n");
    }
}

void connect_components(Circuit *circuit, const char *name1, const char *name2) {
    int index1 = -1, index2 = -1;

    for (int i = 0; i < circuit->num_components; i++) {
        if (strcmp(circuit->components[i].name, name1) == 0) {
            index1 = i;
        }
        if (strcmp(circuit->components[i].name, name2) == 0) {
            index2 = i;
        }
    }

    if (index1 != -1 && index2 != -1) {
        Component *comp1 = &circuit->components[index1];
        Component *comp2 = &circuit->components[index2];

        if (comp1->num_connections < MAX_CONNECTIONS && comp2->num_connections < MAX_CONNECTIONS) {
            comp1->connections[comp1->num_connections++] = index2;
            comp2->connections[comp2->num_connections++] = index1;
        } else {
            fprintf(stderr, "Connection limit reached for one of the components.\n");
        }
    } else {
        fprintf(stderr, "One or both components not found: %s, %s\n", name1, name2);
    }
}

void display_circuit(const Circuit *circuit) {
    printf("Circuit contains %d components:\n", circuit->num_components);
    for (int i = 0; i < circuit->num_components; i++) {
        Component *comp = &circuit->components[i];
        printf("Component %s: ", comp->name);
        switch (comp->type) {
            case RESISTOR: 
                printf("Resistor, Value: %.2f Ohms\n", comp->value); 
                break;
            case CAPACITOR: 
                printf("Capacitor, Value: %.2f F\n", comp->value); 
                break;
            case VOLTAGE_SOURCE: 
                printf("Voltage Source, Value: %.2f V\n", comp->value); 
                break;
        }
        if (comp->num_connections > 0) {
            printf("  Connected to: ");
            for (int j = 0; j < comp->num_connections; j++) {
                printf("%s ", circuit->components[comp->connections[j]].name);
            }
            printf("\n");
        }
    }
}

int main() {
    Circuit circuit;
    initialize_circuit(&circuit);

    add_component(&circuit, "R1", RESISTOR, 100);
    add_component(&circuit, "R2", RESISTOR, 200);
    add_component(&circuit, "C1", CAPACITOR, 0.001);
    add_component(&circuit, "V1", VOLTAGE_SOURCE, 5);

    connect_components(&circuit, "R1", "C1");
    connect_components(&circuit, "C1", "R2");
    connect_components(&circuit, "V1", "R1");

    display_circuit(&circuit);

    return 0;
}