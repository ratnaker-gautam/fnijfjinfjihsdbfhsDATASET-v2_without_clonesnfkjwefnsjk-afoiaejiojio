//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_COMPONENTS 100
#define MAX_CONNECTIONS 100

typedef struct {
    char type[10];
    double value;
    int node1;
    int node2;
} Component;

typedef struct {
    Component components[MAX_COMPONENTS];
    int componentCount;
} Circuit;

typedef struct {
    int connections[MAX_CONNECTIONS][2];
    int connectionCount;
} ConnectionList;

void addComponent(Circuit *circuit, const char *type, double value, int node1, int node2) {
    if (circuit->componentCount < MAX_COMPONENTS) {
        Component comp;
        snprintf(comp.type, sizeof(comp.type), "%s", type);
        comp.value = value;
        comp.node1 = node1;
        comp.node2 = node2;
        circuit->components[circuit->componentCount++] = comp;
    } else {
        printf("Maximum number of components reached.\n");
    }
}

void addConnection(ConnectionList *connections, int node1, int node2) {
    if (connections->connectionCount < MAX_CONNECTIONS) {
        connections->connections[connections->connectionCount][0] = node1;
        connections->connections[connections->connectionCount][1] = node2;
        connections->connectionCount++;
    } else {
        printf("Maximum number of connections reached.\n");
    }
}

void displayCircuit(const Circuit *circuit) {
    printf("Circuit Components:\n");
    for (int i = 0; i < circuit->componentCount; i++) {
        printf("Type: %s, Value: %.2f, Node1: %d, Node2: %d\n",
               circuit->components[i].type,
               circuit->components[i].value,
               circuit->components[i].node1,
               circuit->components[i].node2);
    }
}

double simulateCircuit(const Circuit *circuit, double voltageSource) {
    double totalCurrent = 0.0;

    for (int i = 0; i < circuit->componentCount; i++) {
        Component comp = circuit->components[i];

        if (strcmp(comp.type, "resistor") == 0) {
            double current = voltageSource / comp.value; // Ohm's Law: I = V/R
            totalCurrent += current;
        } else if (strcmp(comp.type, "capacitor") == 0) {
            double charge = comp.value * voltageSource; // Q = CV
            totalCurrent += charge; // Simplified for simulation
        } else if (strcmp(comp.type, "inductor") == 0) {
            double current = voltageSource / comp.value; // Simplified for simulation
            totalCurrent += current;
        }
    }

    return totalCurrent;
}

int main() {
    Circuit circuit = { .componentCount = 0 };
    ConnectionList connections = { .connectionCount = 0 };

    addComponent(&circuit, "resistor", 100.0, 1, 0);
    addComponent(&circuit, "capacitor", 0.01, 1, 0);
    addComponent(&circuit, "inductor", 0.1, 1, 0);
    
    addConnection(&connections, 1, 0);
    addConnection(&connections, 1, 2);
    
    displayCircuit(&circuit);
    
    double voltageSource = 5.0; // 5V voltage source
    double totalCurrent = simulateCircuit(&circuit, voltageSource);
    
    printf("Total Current Flowing in the Circuit: %.2f A\n", totalCurrent);
    
    return 0;
}