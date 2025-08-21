//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_COMPONENTS 100
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    double value; // Resistance for resistors, capacitance for capacitors, etc.
    double current; // Current through the component
    bool is_active; // Is the component in the circuit
} Component;

Component components[MAX_COMPONENTS];
int component_count = 0;

void add_component(const char *name, double value) {
    if (component_count < MAX_COMPONENTS) {
        strncpy(components[component_count].name, name, MAX_NAME_LENGTH);
        components[component_count].value = value;
        components[component_count].current = 0.0;
        components[component_count].is_active = true;
        component_count++;
    } else {
        printf("Maximum number of components reached.\n");
    }
}

void display_components() {
    printf("\nCircuit Components:\n");
    printf("Name\tValue\tCurrent\tActive\n");
    for (int i = 0; i < component_count; i++) {
        if (components[i].is_active) {
            printf("%s\t%.2f\t%.2f\t%s\n", components[i].name, 
                    components[i].value, 
                    components[i].current, 
                    components[i].is_active ? "Yes" : "No");
        }
    }
}

void calculate_currents(double voltage) {
    printf("\nCalculating currents with voltage: %.2fV\n", voltage);
    for (int i = 0; i < component_count; i++) {
        if (components[i].is_active) {
            components[i].current = voltage / components[i].value;
        }
    }
}

void deactivate_component(const char *name) {
    for (int i = 0; i < component_count; i++) {
        if (strcmp(components[i].name, name) == 0) {
            components[i].is_active = false;
            printf("Component %s deactivated.\n", name);
            return;
        }
    }
    printf("Component %s not found.\n", name);
}

void activate_component(const char *name) {
    for (int i = 0; i < component_count; i++) {
        if (strcmp(components[i].name, name) == 0) {
            components[i].is_active = true;
            printf("Component %s activated.\n", name);
            return;
        }
    }
    printf("Component %s not found.\n", name);
}

int main() {
    add_component("R1", 1000);      // 1k Resistor
    add_component("R2", 2000);      // 2k Resistor
    add_component("C1", 0.001);     // 1mF Capacitor

    display_components();

    double voltage;
    printf("\nEnter voltage for calculations: ");
    scanf("%lf", &voltage);

    calculate_currents(voltage);
    display_components();

    char command[20];
    printf("\nDeactivate a component (type name) or 'exit' to quit: ");
    while (true) {
        scanf("%s", command);
        if (strcmp(command, "exit") == 0) {
            break;
        }
        deactivate_component(command);
        display_components();
    }

    printf("\nActivating components...\n");
    for (int i = 0; i < component_count; i++) {
        activate_component(components[i].name);
    }

    display_components();

    return 0;
}