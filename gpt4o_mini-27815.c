//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>

#define MAX_NODES 10
#define MAX_BRANCHES 20

typedef struct {
    double resistance; // Resistance in ohms
    double voltage;    // Voltage in volts (if it's a voltage source)
    int node1;        // Connected node 1
    int node2;        // Connected node 2
} Branch;

typedef struct {
    int nodeCount;                  // Total number of nodes
    int branchCount;                // Total number of branches
    Branch branches[MAX_BRANCHES];  // Branches in the circuit
    int nodeTypes[MAX_NODES];       // Types of nodes: 0 = normal, 1 = voltage source
} Circuit;

void initializeCircuit(Circuit *circuit) {
    circuit->nodeCount = 0;
    circuit->branchCount = 0;
}

void addBranch(Circuit *circuit, double resistance, double voltage, int node1, int node2) {
    if (circuit->branchCount < MAX_BRANCHES) {
        Branch *newBranch = &circuit->branches[circuit->branchCount++];
        newBranch->resistance = resistance;
        newBranch->voltage = voltage;
        newBranch->node1 = node1;
        newBranch->node2 = node2;
    } else {
        printf("Error: Maximum number of branches reached.\n");
    }
}

void setNodeType(Circuit *circuit, int node, int type) {
    if (node < MAX_NODES) {
        circuit->nodeTypes[node] = type;
    } else {
        printf("Error: Invalid node number.\n");
    }
}

void printCircuit(const Circuit *circuit) {
    printf("Circuit:\n");
    for (int i = 0; i < circuit->branchCount; i++) {
        printf("Branch %d: R = %.2f ohms, V = %.2f V, connected to nodes %d and %d\n",
               i + 1, circuit->branches[i].resistance, circuit->branches[i].voltage,
               circuit->branches[i].node1, circuit->branches[i].node2);
    }
}

void analyzeCircuit(const Circuit *circuit) {
    double nodeVoltage[MAX_NODES] = {0};
    double current[MAX_BRANCHES] = {0};
    double conductance[MAX_BRANCHES] = {0};

    // Calculate total conductance for each branch
    for (int i = 0; i < circuit->branchCount; i++) {
        if (circuit->branches[i].resistance > 0) {
            conductance[i] = 1.0 / circuit->branches[i].resistance;
        } else {
            conductance[i] = 0;
        }
    }

    // Computing node voltages using simplified assumptions
    for (int i = 0; i < circuit->branchCount; i++) {
        if (circuit->nodeTypes[circuit->branches[i].node1] == 1) {
            nodeVoltage[circuit->branches[i].node1] = circuit->branches[i].voltage;
        } else if (circuit->nodeTypes[circuit->branches[i].node2] == 1) {
            nodeVoltage[circuit->branches[i].node2] = circuit->branches[i].voltage;
        } else {
            // Simple current balance (assumed)
            current[i] = current[i] * conductance[i];
        }
    }

    // Output results
    printf("Node Voltages:\n");
    for (int i = 0; i < MAX_NODES; i++) {
        if (circuit->nodeTypes[i] != 0) {
            printf("Node %d: %.2f V\n", i, nodeVoltage[i]);
        }
    }

    printf("Branch Currents:\n");
    for (int i = 0; i < circuit->branchCount; i++) {
        printf("Branch %d: %.2f A\n", i + 1, current[i]);
    }
}

int main() {
    Circuit circuit;
    initializeCircuit(&circuit);

    setNodeType(&circuit, 0, 1); // Node 0 is a voltage source
    setNodeType(&circuit, 1, 0); // Node 1 is a normal node
    setNodeType(&circuit, 2, 0); // Node 2 is a normal node

    addBranch(&circuit, 1000, 5.0, 0, 1); // 5V source, 1000 ohm resistor
    addBranch(&circuit, 2000, 0, 1, 2);    // 2000 ohms from node 1 to node 2

    printCircuit(&circuit);
    analyzeCircuit(&circuit);
    
    return 0;
}