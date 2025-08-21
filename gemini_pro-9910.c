//GEMINI-pro DATASET v1.0 Category: Classical Circuit Simulator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_INPUTS 10
#define MAX_OUTPUTS 10

typedef struct node {
  int id;
  char type;
  int num_inputs;
  int inputs[MAX_INPUTS];
  int output;
} node_t;

typedef struct circuit {
  int num_nodes;
  node_t nodes[MAX_NODES];
  int num_inputs;
  int inputs[MAX_INPUTS];
  int num_outputs;
  int outputs[MAX_OUTPUTS];
} circuit_t;

void print_circuit(circuit_t *circuit) {
  printf("Circuit:\n");
  for (int i = 0; i < circuit->num_nodes; i++) {
    node_t *node = &circuit->nodes[i];
    printf("  Node %d: type %c, inputs: ", node->id, node->type);
    for (int j = 0; j < node->num_inputs; j++) {
      printf("%d ", node->inputs[j]);
    }
    printf(", output: %d\n", node->output);
  }
}

void simulate_circuit(circuit_t *circuit) {
  for (int i = 0; i < circuit->num_nodes; i++) {
    node_t *node = &circuit->nodes[i];
    switch (node->type) {
      case 'I':
        node->output = circuit->inputs[node->inputs[0]];
        break;
      case 'O':
        circuit->outputs[node->inputs[0]] = node->output;
        break;
      case 'G':
        node->output = 1;
        for (int j = 0; j < node->num_inputs; j++) {
          node->output &= circuit->nodes[node->inputs[j]].output;
        }
        break;
      case 'F':
        node->output = 0;
        for (int j = 0; j < node->num_inputs; j++) {
          node->output |= circuit->nodes[node->inputs[j]].output;
        }
        break;
      case 'X':
        node->output = !circuit->nodes[node->inputs[0]].output;
        break;
    }
  }
}

int main() {
  circuit_t circuit;

  // Create a circuit with 10 nodes, 2 inputs, and 1 output
  circuit.num_nodes = 10;
  circuit.num_inputs = 2;
  circuit.num_outputs = 1;

  // Create the nodes
  for (int i = 0; i < circuit.num_nodes; i++) {
    circuit.nodes[i].id = i;
  }

  // Set the node types
  circuit.nodes[0].type = 'I';
  circuit.nodes[1].type = 'I';
  circuit.nodes[2].type = 'G';
  circuit.nodes[3].type = 'F';
  circuit.nodes[4].type = 'X';
  circuit.nodes[5].type = 'G';
  circuit.nodes[6].type = 'F';
  circuit.nodes[7].type = 'X';
  circuit.nodes[8].type = 'G';
  circuit.nodes[9].type = 'O';

  // Set the node inputs
  circuit.nodes[2].num_inputs = 2;
  circuit.nodes[2].inputs[0] = 0;
  circuit.nodes[2].inputs[1] = 1;
  circuit.nodes[3].num_inputs = 2;
  circuit.nodes[3].inputs[0] = 0;
  circuit.nodes[3].inputs[1] = 1;
  circuit.nodes[4].num_inputs = 1;
  circuit.nodes[4].inputs[0] = 0;
  circuit.nodes[5].num_inputs = 2;
  circuit.nodes[5].inputs[0] = 2;
  circuit.nodes[5].inputs[1] = 4;
  circuit.nodes[6].num_inputs = 2;
  circuit.nodes[6].inputs[0] = 3;
  circuit.nodes[6].inputs[1] = 4;
  circuit.nodes[7].num_inputs = 1;
  circuit.nodes[7].inputs[0] = 2;
  circuit.nodes[8].num_inputs = 2;
  circuit.nodes[8].inputs[0] = 5;
  circuit.nodes[8].inputs[1] = 6;
  circuit.nodes[9].num_inputs = 1;
  circuit.nodes[9].inputs[0] = 8;

  // Set the node outputs
  circuit.nodes[9].output = -1;

  // Print the circuit
  print_circuit(&circuit);

  // Simulate the circuit
  simulate_circuit(&circuit);

  // Print the circuit outputs
  printf("Circuit outputs:\n");
  for (int i = 0; i < circuit.num_outputs; i++) {
    printf("  Output %d: %d\n", i, circuit.outputs[i]);
  }

  return 0;
}