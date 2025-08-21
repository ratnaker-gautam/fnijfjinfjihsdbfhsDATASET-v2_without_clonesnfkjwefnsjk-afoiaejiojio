//Falcon-180B DATASET v1.0 Category: Classical Circuit Simulator ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define MAX_COMPONENTS 100
#define MAX_NODES 1000
#define PI 3.14159265358979323846

// Define the structure for a component
typedef struct {
    char name[20];
    int num_nodes;
    double value;
} Component;

// Define the structure for a node
typedef struct {
    int index;
    double voltage;
} Node;

// Define the structure for a circuit
typedef struct {
    int num_components;
    int num_nodes;
    Component components[MAX_COMPONENTS];
    Node nodes[MAX_NODES];
} Circuit;

// Define the function prototypes
void create_circuit(Circuit* circuit);
void add_component(Circuit* circuit);
void add_node(Circuit* circuit);
void connect_components(Circuit* circuit);
void calculate_voltages(Circuit* circuit);

// Define the main function
int main() {
    Circuit circuit;
    create_circuit(&circuit);
    add_component(&circuit);
    add_node(&circuit);
    connect_components(&circuit);
    calculate_voltages(&circuit);
    return 0;
}

// Define the function to create a circuit
void create_circuit(Circuit* circuit) {
    circuit->num_components = 0;
    circuit->num_nodes = 0;
}

// Define the function to add a component
void add_component(Circuit* circuit) {
    Component component;
    printf("Enter the name of the component: ");
    scanf("%s", component.name);
    printf("Enter the number of nodes: ");
    scanf("%d", &component.num_nodes);
    printf("Enter the value of the component: ");
    scanf("%lf", &component.value);
    circuit->components[circuit->num_components++] = component;
}

// Define the function to add a node
void add_node(Circuit* circuit) {
    Node node;
    printf("Enter the index of the node: ");
    scanf("%d", &node.index);
    circuit->nodes[circuit->num_nodes++] = node;
}

// Define the function to connect components
void connect_components(Circuit* circuit) {
    printf("Enter the indices of the nodes to connect: ");
    int index1, index2;
    scanf("%d %d", &index1, &index2);
    circuit->nodes[index1].voltage = circuit->nodes[index2].voltage;
}

// Define the function to calculate voltages
void calculate_voltages(Circuit* circuit) {
    for (int i = 0; i < circuit->num_components; i++) {
        Component component = circuit->components[i];
        for (int j = 0; j < component.num_nodes; j++) {
            int node_index = circuit->nodes[component.num_nodes*i + j].index;
            double voltage = component.value * sin(2*PI*node_index/component.num_nodes);
            circuit->nodes[node_index].voltage += voltage;
        }
    }
}