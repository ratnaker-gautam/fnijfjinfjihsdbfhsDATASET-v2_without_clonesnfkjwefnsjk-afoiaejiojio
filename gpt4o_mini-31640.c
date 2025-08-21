//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

/* Define a structure for a basic circuit component */
typedef struct Component {
    char name[20];
    char type[10]; // Types: Resistor, Capacitor, Inductor, Voltage Source
    double value;
    struct Component* next; // Pointer to the next component
} Component;

/* Function to create a new component */
Component* createComponent(const char* name, const char* type, double value) {
    Component* newComponent = (Component*)malloc(sizeof(Component));
    if (newComponent == NULL) {
        printf("Memory allocation for new component failed!\n");
        exit(1);
    }
    strncpy(newComponent->name, name, sizeof(newComponent->name) - 1);
    strncpy(newComponent->type, type, sizeof(newComponent->type) - 1);
    newComponent->value = value;
    newComponent->next = NULL;
    return newComponent;
}

/* Function to simulate a series circuit */
double simulateSeries(Component* head) {
    double totalResistance = 0.0;
    
    while (head != NULL) {
        if (strcmp(head->type, "Resistor") == 0) {
            totalResistance += head->value;
        }
        head = head->next;
    }
    
    return totalResistance;
}

/* Function to determine the total capacitance in parallel */
double simulateParallel(Component* head) {
    double totalCapacitance = 0.0;
    
    while (head != NULL) {
        if (strcmp(head->type, "Capacitor") == 0) {
            totalCapacitance += head->value;
        }
        head = head->next;
    }
    
    return totalCapacitance;
}

/* Function to add a component to the circuit */
void addComponent(Component** head, Component* newComponent) {
    newComponent->next = *head;
    *head = newComponent;
}

/* Function to print the circuit components for debugging */
void printComponents(Component* head) {
    while (head != NULL) {
        printf("Component: %s | Type: %s | Value: %.2f\n", 
                head->name, head->type, head->value);
        head = head->next;
    }
}

/* Clean up memory allocated to the components */
void freeComponents(Component* head) {
    Component* tmp;
    while (head != NULL) {
        tmp = head;
        head = head->next;
        free(tmp);
    }
}

int main() {
    Component* circuit = NULL;

    // Adding components to the circuit
    addComponent(&circuit, createComponent("R1", "Resistor", 100));
    addComponent(&circuit, createComponent("R2", "Resistor", 200));
    addComponent(&circuit, createComponent("C1", "Capacitor", 10e-6));
    addComponent(&circuit, createComponent("R3", "Resistor", 150));
    addComponent(&circuit, createComponent("C2", "Capacitor", 5e-6));

    // Print all components
    printf("Circuit Components:\n");
    printComponents(circuit);

    // Simulating calculations
    double totalResistance = simulateSeries(circuit);
    printf("Total Resistance in Series: %.2f Ohm\n", totalResistance);

    double totalCapacitance = simulateParallel(circuit);
    printf("Total Capacitance in Parallel: %.2e F\n", totalCapacitance);

    // Free allocated memory
    freeComponents(circuit);
    return 0;
}