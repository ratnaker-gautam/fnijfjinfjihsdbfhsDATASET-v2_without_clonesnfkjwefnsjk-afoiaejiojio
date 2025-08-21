//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_COMPONENTS 100
#define MAX_NODES 50

typedef enum {
    RESISTOR,
    CAPACITOR,
    INDUCTOR,
    VOLTAGE_SOURCE,
    CURRENT_SOURCE
} ComponentType;

typedef struct {
    ComponentType type;
    double value; // Resistance in ohms, capacitance in farads, inductance in henries
    int node1, node2; // Connection points
} Component;

typedef struct {
    int id;
    double voltage; // Node voltage
} Node;

Component circuit[MAX_COMPONENTS];
Node nodes[MAX_NODES];

int componentCount = 0;
int nodeCount = 0;

void addComponent(ComponentType type, double value, int node1, int node2) {
    if (componentCount >= MAX_COMPONENTS) {
        fprintf(stderr, "Max components reached\n");
        exit(EXIT_FAILURE);
    }
    circuit[componentCount].type = type;
    circuit[componentCount].value = value;
    circuit[componentCount].node1 = node1;
    circuit[componentCount].node2 = node2;
    componentCount++;
}

void addNode(int id, double voltage) {
    if (nodeCount >= MAX_NODES) {
        fprintf(stderr, "Max nodes reached\n");
        exit(EXIT_FAILURE);
    }
    nodes[nodeCount].id = id;
    nodes[nodeCount].voltage = voltage;
    nodeCount++;
}

void printCircuit() {
    printf("Circuit Components:\n");
    for (int i = 0; i < componentCount; i++) {
        switch (circuit[i].type) {
            case RESISTOR:
                printf("Resistor: %f ohms between Node %d and Node %d\n", circuit[i].value, circuit[i].node1, circuit[i].node2);
                break;
            case CAPACITOR:
                printf("Capacitor: %f farads between Node %d and Node %d\n", circuit[i].value, circuit[i].node1, circuit[i].node2);
                break;
            case INDUCTOR:
                printf("Inductor: %f henries between Node %d and Node %d\n", circuit[i].value, circuit[i].node1, circuit[i].node2);
                break;
            case VOLTAGE_SOURCE:
                printf("Voltage Source: %f volts between Node %d and Node %d\n", circuit[i].value, circuit[i].node1, circuit[i].node2);
                break;
            case CURRENT_SOURCE:
                printf("Current Source: %f amps between Node %d and Node %d\n", circuit[i].value, circuit[i].node1, circuit[i].node2);
                break;
        }
    }
}

void simulate() {
    // Simple simulation example, just prints node voltages
    printf("\nSimulated Node Voltages:\n");
    for (int i = 0; i < nodeCount; i++) {
        printf("Node %d: Voltage %f V\n", nodes[i].id, nodes[i].voltage);
    }
}

void initializeNodes(double initialVoltages[], int numNodes) {
    for (int i = 0; i < numNodes; i++) {
        addNode(i, initialVoltages[i]);
    }
}

int main() {
    double initialVoltages[] = {0, 5, 10};
    initializeNodes(initialVoltages, 3);

    addComponent(RESISTOR, 1000.0, 0, 1); // 1k ohm resistor between node 0 and 1
    addComponent(CAPACITOR, 0.000001, 1, 2); // 1uF capacitor between node 1 and 2
    addComponent(VOLTAGE_SOURCE, 5.0, 0, 2); // 5V source from node 0 to 2
    addComponent(CURRENT_SOURCE, 0.01, 1, 2); // 10mA source between node 1 and 2

    printCircuit();
    simulate();

    return 0;
}