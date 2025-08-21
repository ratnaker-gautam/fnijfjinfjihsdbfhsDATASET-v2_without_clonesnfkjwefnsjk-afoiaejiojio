//GEMINI-pro DATASET v1.0 Category: Classical Circuit Simulator ; Style: modular
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_WIRES 100
#define MAX_PORTS 100

typedef enum {
    NODE_TYPE_INPUT,
    NODE_TYPE_OUTPUT,
    NODE_TYPE_AND,
    NODE_TYPE_OR,
    NODE_TYPE_NOT,
    NODE_TYPE_XOR
} node_type_t;

typedef struct {
    node_type_t type;
    int num_inputs;
    int inputs[2];
    bool output;
} node_t;

typedef struct {
    int num_nodes;
    node_t nodes[MAX_NODES];
} circuit_t;

typedef struct {
    int num_wires;
    int wires[MAX_WIRES];
} wire_map_t;

typedef struct {
    int num_ports;
    int ports[MAX_PORTS];
} port_map_t;

circuit_t circuit;
wire_map_t wire_map;
port_map_t port_map;

void circuit_init() {
    circuit.num_nodes = 0;
    wire_map.num_wires = 0;
    port_map.num_ports = 0;
}

void circuit_add_node(node_type_t type, int num_inputs, int inputs[2]) {
    node_t node;

    node.type = type;
    node.num_inputs = num_inputs;
    memcpy(node.inputs, inputs, sizeof(int) * num_inputs);
    node.output = false;

    circuit.nodes[circuit.num_nodes++] = node;
}

void circuit_add_wire(int wire1, int wire2) {
    wire_map.wires[wire_map.num_wires++] = wire1;
    wire_map.wires[wire_map.num_wires++] = wire2;
}

void circuit_add_port(int port) {
    port_map.ports[port_map.num_ports++] = port;
}

void circuit_simulate() {
    int i, j, k;

    for (i = 0; i < circuit.num_nodes; i++) {
        node_t *node = &circuit.nodes[i];

        switch (node->type) {
            case NODE_TYPE_INPUT:
                node->output = false;
                for (j = 0; j < port_map.num_ports; j++) {
                    if (port_map.ports[j] == i) {
                        node->output = true;
                    }
                }
                break;
            case NODE_TYPE_OUTPUT:
                node->output = false;
                for (j = 0; j < wire_map.num_wires; j++) {
                    if (wire_map.wires[j] == i) {
                        node->output = true;
                    }
                }
                break;
            case NODE_TYPE_AND:
                node->output = false;
                for (j = 0; j < node->num_inputs; j++) {
                    node->output &= circuit.nodes[node->inputs[j]].output;
                }
                break;
            case NODE_TYPE_OR:
                node->output = false;
                for (j = 0; j < node->num_inputs; j++) {
                    node->output |= circuit.nodes[node->inputs[j]].output;
                }
                break;
            case NODE_TYPE_NOT:
                node->output = !circuit.nodes[node->inputs[0]].output;
                break;
            case NODE_TYPE_XOR:
                node->output = false;
                for (j = 0; j < node->num_inputs; j++) {
                    bool input1 = circuit.nodes[node->inputs[j]].output;
                    for (k = j + 1; k < node->num_inputs; k++) {
                        bool input2 = circuit.nodes[node->inputs[k]].output;
                        node->output ^= input1 ^ input2;
                    }
                }
                break;
        }
    }
}

void circuit_print() {
    int i;

    printf("Circuit:\n");
    for (i = 0; i < circuit.num_nodes; i++) {
        node_t *node = &circuit.nodes[i];

        printf("Node %d: ", i);
        switch (node->type) {
            case NODE_TYPE_INPUT:
                printf("Input\n");
                break;
            case NODE_TYPE_OUTPUT:
                printf("Output\n");
                break;
            case NODE_TYPE_AND:
                printf("AND(%d, %d)\n", node->inputs[0], node->inputs[1]);
                break;
            case NODE_TYPE_OR:
                printf("OR(%d, %d)\n", node->inputs[0], node->inputs[1]);
                break;
            case NODE_TYPE_NOT:
                printf("NOT(%d)\n", node->inputs[0]);
                break;
            case NODE_TYPE_XOR:
                printf("XOR(%d, %d)\n", node->inputs[0], node->inputs[1]);
                break;
        }
    }

    printf("Wires:\n");
    for (i = 0; i < wire_map.num_wires; i++) {
        printf("Wire %d: %d -> %d\n", i, wire_map.wires[i], wire_map.wires[i + 1]);
        i++;
    }

    printf("Ports:\n");
    for (i = 0; i < port_map.num_ports; i++) {
        printf("Port %d: %d\n", i, port_map.ports[i]);
    }
}

int main() {
    circuit_init();

    circuit_add_node(NODE_TYPE_INPUT, 0, NULL);
    circuit_add_node(NODE_TYPE_INPUT, 0, NULL);
    circuit_add_node(NODE_TYPE_AND, 2, (int[]) {0, 1});
    circuit_add_node(NODE_TYPE_OUTPUT, 1, (int[]) {2});

    circuit_add_wire(0, 2);
    circuit_add_wire(1, 2);

    circuit_add_port(0);
    circuit_add_port(1);

    circuit_simulate();

    circuit_print();

    return 0;
}