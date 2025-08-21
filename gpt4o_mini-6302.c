//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

#define MAX_COMPONENTS 100
#define MAX_CONNECTIONS 100

typedef struct {
    char name[10];
    double value; // In ohms for resistors, farads for capacitors, henries for inductors
    bool isActive;
} Component;

typedef struct {
    int fromComponent;
    int toComponent;
} Connection;

Component components[MAX_COMPONENTS];
Connection connections[MAX_CONNECTIONS];
int componentCount = 0;
int connectionCount = 0;

void addComponent(const char* name, double value) {
    if (componentCount < MAX_COMPONENTS) {
        snprintf(components[componentCount].name, sizeof(components[componentCount].name), "%s", name);
        components[componentCount].value = value;
        components[componentCount].isActive = true;
        componentCount++;
    } else {
        printf("Error: Maximum number of components reached.\n");
    }
}

void addConnection(int from, int to) {
    if (connectionCount < MAX_CONNECTIONS) {
        connections[connectionCount].fromComponent = from;
        connections[connectionCount].toComponent = to;
        connectionCount++;
    } else {
        printf("Error: Maximum number of connections reached.\n");
    }
}

void simulateCircuit() {
    double totalResistance = 0;
    double totalCapacitance = 0;
    double totalInductance = 0;

    for (int i = 0; i < componentCount; i++) {
        if (components[i].isActive) {
            if (components[i].value > 0) {
                totalResistance += components[i].value; // Treating all values as resistances for simplicity
            }
        }
    }

    printf("\nTotal Resistance in the Circuit: %.2f Ohms\n", totalResistance);

    for (int i = 0; i < connectionCount; i++) {
        int from = connections[i].fromComponent;
        int to = connections[i].toComponent;

        if (components[from].isActive && components[to].isActive) {
            printf("Connection from %s to %s exists.\n", components[from].name, components[to].name);
        }
    }

    // Simplified behavior; more complex simulations would be needed.
}

void printCircuit() {
    printf("\nCurrent Circuit Configuration:\n");
    for (int i = 0; i < componentCount; i++) {
        printf("Component %d: %s, Value: %.2f, Status: %s\n", 
               i, 
               components[i].name, 
               components[i].value, 
               components[i].isActive ? "Active" : "Inactive");
    }

    for (int i = 0; i < connectionCount; i++) {
        printf("Connection %d: from %s to %s\n", 
               i, 
               components[connections[i].fromComponent].name, 
               components[connections[i].toComponent].name);
    }
}

int main() {
    addComponent("R1", 100.0); // Resistor 1
    addComponent("R2", 150.0); // Resistor 2
    addComponent("C1", 0.01);   // Capacitor
    addComponent("L1", 0.1);    // Inductor

    addConnection(0, 1); // R1 to R2
    addConnection(1, 2); // R2 to C1
    addConnection(2, 3); // C1 to L1

    printCircuit();
    simulateCircuit();

    return 0;
}