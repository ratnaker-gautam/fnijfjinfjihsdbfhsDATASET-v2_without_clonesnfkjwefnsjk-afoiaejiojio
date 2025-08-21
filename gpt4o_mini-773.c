//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_COMPONENTS 100

typedef struct {
    char name[20];
    char type[20];
    double value;
    int connected[2]; // Only two connections for simplicity
} Component;

typedef struct {
    Component components[MAX_COMPONENTS];
    int componentCount;
} Circuit;

void initializeCircuit(Circuit *circuit) {
    circuit->componentCount = 0;
}

void addComponent(Circuit *circuit, const char *name, const char *type, double value) {
    if (circuit->componentCount < MAX_COMPONENTS) {
        Component newComponent;
        strcpy(newComponent.name, name);
        strcpy(newComponent.type, type);
        newComponent.value = value;
        newComponent.connected[0] = -1; // No connection
        newComponent.connected[1] = -1; // No connection
        
        circuit->components[circuit->componentCount] = newComponent;
        circuit->componentCount++;
    } else {
        printf("Cannot add more components. Max limit reached.\n");
    }
}

void connectComponents(Circuit *circuit, const char *name1, const char *name2) {
    int index1 = -1, index2 = -1;
    
    for (int i = 0; i < circuit->componentCount; i++) {
        if (strcmp(circuit->components[i].name, name1) == 0) {
            index1 = i;
        }
        if (strcmp(circuit->components[i].name, name2) == 0) {
            index2 = i;
        }
    }
    
    if (index1 != -1 && index2 != -1) {
        circuit->components[index1].connected[0] = index2;
        circuit->components[index2].connected[0] = index1; // Bi-directional
    } else {
        printf("Connection failed. Check component names.\n");
    }
}

void printCircuit(Circuit *circuit) {
    printf("Circuit Components:\n");
    for (int i = 0; i < circuit->componentCount; i++) {
        printf("Name: %s, Type: %s, Value: %.2f, Connections: [%d, %d]\n", 
                circuit->components[i].name, circuit->components[i].type, 
                circuit->components[i].value, 
                circuit->components[i].connected[0], 
                circuit->components[i].connected[1]);
    }
}

double calculateTotalResistance(Circuit *circuit) {
    double totalResistance = 0;
    for (int i = 0; i < circuit->componentCount; i++) {
        if (strcmp(circuit->components[i].type, "resistor") == 0) {
            totalResistance += circuit->components[i].value;
        }
    }
    return totalResistance;
}

int main() {
    Circuit myCircuit;
    initializeCircuit(&myCircuit);
    
    addComponent(&myCircuit, "R1", "resistor", 100.0);
    addComponent(&myCircuit, "R2", "resistor", 200.0);
    addComponent(&myCircuit, "C1", "capacitor", 150.0);
    addComponent(&myCircuit, "R3", "resistor", 50.0);
    
    connectComponents(&myCircuit, "R1", "R2");
    connectComponents(&myCircuit, "R2", "C1");
    connectComponents(&myCircuit, "R2", "R3");
    
    printCircuit(&myCircuit);
    
    double totalResistance = calculateTotalResistance(&myCircuit);
    printf("Total resistance in the circuit: %.2f ohms\n", totalResistance);
    
    return 0;
}