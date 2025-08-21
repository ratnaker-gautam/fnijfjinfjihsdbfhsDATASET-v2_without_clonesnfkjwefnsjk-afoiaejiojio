//GEMINI-pro DATASET v1.0 Category: Classical Circuit Simulator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_INPUTS 10
#define MAX_OUTPUTS 10

typedef struct {
  int num_inputs;
  int num_outputs;
  int inputs[MAX_INPUTS];
  int outputs[MAX_OUTPUTS];
  int type;
} Node;

Node nodes[MAX_NODES];
int num_nodes;

void add_node(int type, int num_inputs, int num_outputs, int *inputs, int *outputs) {
  nodes[num_nodes].type = type;
  nodes[num_nodes].num_inputs = num_inputs;
  nodes[num_nodes].num_outputs = num_outputs;
  memcpy(nodes[num_nodes].inputs, inputs, sizeof(int) * num_inputs);
  memcpy(nodes[num_nodes].outputs, outputs, sizeof(int) * num_outputs);
  num_nodes++;
}

int main() {
  // Parse the circuit description.
  char *line = NULL;
  size_t len = 0;
  ssize_t read;
  while ((read = getline(&line, &len, stdin)) != -1) {
    // Split the line into tokens.
    char *tokens[5];
    int num_tokens = 0;
    char *token = strtok(line, " ");
    while (token != NULL) {
      tokens[num_tokens++] = token;
      token = strtok(NULL, " ");
    }

    // Parse the node type.
    int type = -1;
    if (strcmp(tokens[0], "INPUT") == 0) {
      type = 0;
    } else if (strcmp(tokens[0], "OUTPUT") == 0) {
      type = 1;
    } else if (strcmp(tokens[0], "AND") == 0) {
      type = 2;
    } else if (strcmp(tokens[0], "OR") == 0) {
      type = 3;
    } else if (strcmp(tokens[0], "NOT") == 0) {
      type = 4;
    }

    // Parse the number of inputs and outputs.
    int num_inputs = atoi(tokens[1]);
    int num_outputs = atoi(tokens[2]);

    // Parse the inputs and outputs.
    int inputs[MAX_INPUTS];
    int outputs[MAX_OUTPUTS];
    for (int i = 0; i < num_inputs; i++) {
      inputs[i] = atoi(tokens[3 + i]);
    }
    for (int i = 0; i < num_outputs; i++) {
      outputs[i] = atoi(tokens[3 + num_inputs + i]);
    }

    // Add the node to the circuit.
    add_node(type, num_inputs, num_outputs, inputs, outputs);
  }

  // Simulate the circuit.
  int inputs[MAX_INPUTS];
  int outputs[MAX_OUTPUTS];
  while (1) {
    // Get the input values.
    for (int i = 0; i < MAX_INPUTS; i++) {
      scanf("%d", &inputs[i]);
    }

    // Perform a forward pass through the circuit.
    for (int i = 0; i < num_nodes; i++) {
      Node *node = &nodes[i];
      int value = 0;
      switch (node->type) {
        case 0:  // INPUT
          value = inputs[node->inputs[0]];
          break;
        case 1:  // OUTPUT
          outputs[node->outputs[0]] = value;
          break;
        case 2:  // AND
          value = inputs[node->inputs[0]] & inputs[node->inputs[1]];
          break;
        case 3:  // OR
          value = inputs[node->inputs[0]] | inputs[node->inputs[1]];
          break;
        case 4:  // NOT
          value = !inputs[node->inputs[0]];
          break;
      }
      for (int j = 0; j < node->num_outputs; j++) {
        inputs[node->outputs[j]] = value;
      }
    }

    // Print the output values.
    for (int i = 0; i < MAX_OUTPUTS; i++) {
      printf("%d ", outputs[i]);
    }
    printf("\n");
  }

  return 0;
}