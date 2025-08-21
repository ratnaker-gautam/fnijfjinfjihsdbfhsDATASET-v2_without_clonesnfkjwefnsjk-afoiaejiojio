//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_NODES 100
#define MAX_EDGES 200

typedef struct {
    double resistance; // Resistance in Ohms
} Resistor;

typedef struct {
    double voltage; // Voltage in Volts
} VoltageSource;

typedef struct {
    int start; // Start node for the edge
    int end;   // End node for the edge
} Edge;

typedef struct {
    Resistor resistors[MAX_NODES];
    VoltageSource voltageSources[MAX_NODES];
    Edge edges[MAX_EDGES];
    int numNodes;
    int numEdges;
} Circuit;

Circuit circuit;

// Function prototypes
void addResistor(int nodeIndex, double resistance);
void addVoltageSource(int nodeIndex, double voltage);
void addEdge(int startNode, int endNode);
double calculateEquivalentResistance(int nodeIndex);
void printCircuit();

int main() {
    circuit.numNodes = 0;
    circuit.numEdges = 0;

    // Adding some resistors and voltage sources to the circuit
    addResistor(0, 100.0);
    addResistor(1, 200.0);
    addVoltageSource(0, 5.0);
    addEdge(0, 1);

    // Displaying the circuit
    printCircuit();

    // Calculating equivalent resistance
    double eqResistance = calculateEquivalentResistance(0);
    printf("Equivalent Resistance for Node 0: %.2f Ohms\n", eqResistance);
    
    return 0;
}

void addResistor(int nodeIndex, double resistance) {
    if (nodeIndex >= MAX_NODES) {
        printf("Exceeded maximum number of nodes.\n");
        return;
    }

    circuit.resistors[nodeIndex].resistance = resistance;
    circuit.numNodes++;
}

void addVoltageSource(int nodeIndex, double voltage) {
    if (nodeIndex >= MAX_NODES) {
        printf("Exceeded maximum number of nodes.\n");
        return;
    }

    circuit.voltageSources[nodeIndex].voltage = voltage;
    circuit.numNodes++;
}

void addEdge(int startNode, int endNode) {
    if (circuit.numEdges >= MAX_EDGES) {
        printf("Exceeded maximum number of edges.\n");
        return;
    }

    if (startNode >= circuit.numNodes || endNode >= circuit.numNodes) {
        printf("Invalid nodes for edge.\n");
        return;
    }

    circuit.edges[circuit.numEdges].start = startNode;
    circuit.edges[circuit.numEdges].end = endNode;
    circuit.numEdges++;
}

double calculateEquivalentResistance(int nodeIndex) {
    double totalResistance = 0.0;

    for (int i = 0; i < circuit.numEdges; i++) {
        if (circuit.edges[i].start == nodeIndex || circuit.edges[i].end == nodeIndex) {
            int resistorNode = circuit.edges[i].start == nodeIndex ? circuit.edges[i].end : circuit.edges[i].start;
            totalResistance += circuit.resistors[resistorNode].resistance;
        }
    }

    return totalResistance;
}

void printCircuit() {
    printf("Circuit Configuration:\n");
    for (int i = 0; i < circuit.numNodes; i++) {
        printf("Node %d: ", i);
        if (circuit.voltageSources[i].voltage > 0) {
            printf("Voltage source: %.2f V\n", circuit.voltageSources[i].voltage);
        } else if (circuit.resistors[i].resistance > 0) {
            printf("Resistor: %.2f Ohms\n", circuit.resistors[i].resistance);
        } else {
            printf("Empty node\n");
        }
    }

    printf("\nEdges:\n");
    for (int i = 0; i < circuit.numEdges; i++) {
        printf("Edge from Node %d to Node %d\n", circuit.edges[i].start, circuit.edges[i].end);
    }
}