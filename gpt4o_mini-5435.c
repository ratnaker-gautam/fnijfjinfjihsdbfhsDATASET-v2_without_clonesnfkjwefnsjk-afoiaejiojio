//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_COMPONENTS 3

typedef struct {
    char type; // 'R' for Resistor, 'C' for Capacitor, 'L' for Inductor
    double value; // value of the component (Ohms for R, Farads for C, Henrys for L)
    double voltage; // voltage across the component
    double current; // current through the component
} Component;

// Function Prototypes
void* simulate_component(void* arg);
void print_component_status(Component* comp);

int main() {
    pthread_t threads[NUM_COMPONENTS];
    Component components[NUM_COMPONENTS];

    // Initialize components (examples)
    components[0] = (Component){.type = 'R', .value = 100.0, .voltage = 10.0};
    components[1] = (Component){.type = 'C', .value = 0.001, .voltage = 5.0}; // 1000 uF
    components[2] = (Component){.type = 'L', .value = 0.01, .voltage = 20.0}; // 10 mH

    // Create threads to simulate each component
    for (int i = 0; i < NUM_COMPONENTS; i++) {
        if (pthread_create(&threads[i], NULL, simulate_component, (void*)&components[i])) {
            fprintf(stderr, "Error creating thread for component %d\n", i);
            return 1;
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_COMPONENTS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print final statuses of components
    for (int i = 0; i < NUM_COMPONENTS; i++) {
        print_component_status(&components[i]);
    }

    return 0;
}

void* simulate_component(void* arg) {
    Component* comp = (Component*)arg;

    switch (comp->type) {
        case 'R': // Resistor - Ohm's Law V = IR
            comp->current = comp->voltage / comp->value; // I = V/R
            break;
        case 'C': // Capacitor - I = C (dV/dt), here we assume a unit change over time
            comp->current = comp->value * (comp->voltage); // simple model
            break;
        case 'L': // Inductor - V = L (dI/dt), here we assume a unit change over time
            comp->current = comp->voltage / comp->value; // I = V/L
            break;
        default:
            fprintf(stderr, "Unknown component type\n");
            break;
    }

    return NULL;
}

void print_component_status(Component* comp) {
    printf("Component Type: %c\n", comp->type);
    printf("Value: %.2f\n", comp->value);
    printf("Voltage: %.2f\n", comp->voltage);
    printf("Current: %.2f\n", comp->current);
    printf("-------------------------\n");
}