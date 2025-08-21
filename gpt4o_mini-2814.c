//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_COMPONENTS 100
#define MAX_NAME_LENGTH 20

typedef enum {
    RESISTOR,
    CAPACITOR,
    INDUCTOR,
    INDEPENDENT_SOURCE,
    DEPENDENT_SOURCE
} ComponentType;

typedef struct {
    char name[MAX_NAME_LENGTH];
    ComponentType type;
    double value; // Value of the component (Ohms for resistors, Farads for capacitors, etc.)
    double voltage; // Voltage across the component (for sources)
    double current; // Current through the component
} CircuitComponent;

typedef struct {
    CircuitComponent components[MAX_COMPONENTS];
    int count;
} Circuit;

// Function to initialize a circuit
void initCircuit(Circuit* circuit) {
    circuit->count = 0;
}

// Function to add a component to the circuit
int addComponent(Circuit* circuit, const char* name, ComponentType type, double value) {
    if (circuit->count >= MAX_COMPONENTS) {
        printf("Cannot add more components, limit reached!\n");
        return -1;
    }
    strcpy(circuit->components[circuit->count].name, name);
    circuit->components[circuit->count].type = type;
    circuit->components[circuit->count].value = value;
    circuit->components[circuit->count].voltage = 0.0;
    circuit->components[circuit->count].current = 0.0;
    circuit->count++;
    return 0;
}

// Function to simulate the circuit
void simulateCircuit(Circuit* circuit) {
    double totalResistance = 0.0;
    double totalCurrent = 0.0;

    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == RESISTOR) {
            totalResistance += circuit->components[i].value;
        } else if (circuit->components[i].type == INDEPENDENT_SOURCE) {
            totalCurrent += circuit->components[i].current;
        }
    }
    
    double totalVoltage = totalCurrent * totalResistance;

    printf("\nCircuit Simulation Results:\n");
    printf("Total Resistance: %.2f Ohms\n", totalResistance);
    printf("Total Voltage: %.2f Volts\n", totalVoltage);
    
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == RESISTOR) {
            circuit->components[i].current = totalVoltage / circuit->components[i].value;
            printf("Current through %s: %.2f Amps\n", circuit->components[i].name, circuit->components[i].current);
        } else if (circuit->components[i].type == INDEPENDENT_SOURCE) {
            printf("Independent source %s: Voltage=%.2f V, Current=%.2f A\n", 
                   circuit->components[i].name, circuit->components[i].voltage, circuit->components[i].current);
        }
    }
}

// Function to print the circuit components
void printCircuit(Circuit* circuit) {
    printf("\nCircuit Components:\n");
    for (int i = 0; i < circuit->count; i++) {
        CircuitComponent* comp = &circuit->components[i];
        char* typeStr[] = {"Resistor", "Capacitor", "Inductor", "Independent Source", "Dependent Source"};
        printf("%s: %s, Value: %.2f\n", typeStr[comp->type], comp->name, comp->value);
    }
}

int main() {
    Circuit circuit;
    initCircuit(&circuit);

    addComponent(&circuit, "R1", RESISTOR, 100.0);
    addComponent(&circuit, "R2", RESISTOR, 200.0);
    addComponent(&circuit, "I1", INDEPENDENT_SOURCE, 0.0);
    
    circuit.components[0].current = 0.5; // Setting some initial current for independent source
    circuit.components[2].voltage = 0.0; // Assuming independent source voltage is 0V for this example

    printCircuit(&circuit);

    simulateCircuit(&circuit);
    
    return 0;
}