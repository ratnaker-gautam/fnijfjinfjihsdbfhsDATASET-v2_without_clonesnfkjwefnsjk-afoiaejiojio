//GEMINI-pro DATASET v1.0 Category: Classical Circuit Simulator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

#define MAX_NODES 1024
#define MAX_EDGES 1024

typedef struct _node {
  int id;
  char *name;
  int num_inputs;
  int num_outputs;
  int *inputs;
  int *outputs;
} node_t;

typedef struct _edge {
  int id;
  int src;
  int dst;
  int weight;
} edge_t;

typedef struct _circuit {
  int num_nodes;
  int num_edges;
  node_t *nodes;
  edge_t *edges;
} circuit_t;

circuit_t *create_circuit(int num_nodes, int num_edges) {
  circuit_t *circuit = malloc(sizeof(circuit_t));
  if (!circuit) {
    return NULL;
  }

  circuit->num_nodes = num_nodes;
  circuit->num_edges = num_edges;

  circuit->nodes = malloc(sizeof(node_t) * num_nodes);
  if (!circuit->nodes) {
    free(circuit);
    return NULL;
  }

  circuit->edges = malloc(sizeof(edge_t) * num_edges);
  if (!circuit->edges) {
    free(circuit->nodes);
    free(circuit);
    return NULL;
  }

  return circuit;
}

void destroy_circuit(circuit_t *circuit) {
  for (int i = 0; i < circuit->num_nodes; i++) {
    free(circuit->nodes[i].name);
    free(circuit->nodes[i].inputs);
    free(circuit->nodes[i].outputs);
  }

  free(circuit->nodes);
  free(circuit->edges);

  free(circuit);
}

int add_node(circuit_t *circuit, char *name, int num_inputs, int num_outputs) {
  if (circuit->num_nodes >= MAX_NODES) {
    return -1;
  }

  node_t *node = &circuit->nodes[circuit->num_nodes++];

  node->id = circuit->num_nodes;
  node->name = malloc(strlen(name) + 1);
  if (!node->name) {
    return -1;
  }
  strcpy(node->name, name);

  node->num_inputs = num_inputs;
  node->num_outputs = num_outputs;

  node->inputs = malloc(sizeof(int) * num_inputs);
  if (!node->inputs) {
    free(node->name);
    return -1;
  }

  node->outputs = malloc(sizeof(int) * num_outputs);
  if (!node->outputs) {
    free(node->name);
    free(node->inputs);
    return -1;
  }

  return node->id;
}

int add_edge(circuit_t *circuit, int src, int dst, int weight) {
  if (circuit->num_edges >= MAX_EDGES) {
    return -1;
  }

  edge_t *edge = &circuit->edges[circuit->num_edges++];

  edge->id = circuit->num_edges;
  edge->src = src;
  edge->dst = dst;
  edge->weight = weight;

  return edge->id;
}

void print_circuit(circuit_t *circuit) {
  printf("Circuit has %d nodes and %d edges\n", circuit->num_nodes, circuit->num_edges);

  for (int i = 0; i < circuit->num_nodes; i++) {
    node_t *node = &circuit->nodes[i];

    printf("Node %d: %s\n", node->id, node->name);

    for (int j = 0; j < node->num_inputs; j++) {
      printf("  Input %d: %d\n", j, node->inputs[j]);
    }

    for (int j = 0; j < node->num_outputs; j++) {
      printf("  Output %d: %d\n", j, node->outputs[j]);
    }
  }

  for (int i = 0; i < circuit->num_edges; i++) {
    edge_t *edge = &circuit->edges[i];

    printf("Edge %d: %d -> %d (weight %d)\n", edge->id, edge->src, edge->dst, edge->weight);
  }
}

int main(int argc, char **argv) {
  if (argc < 3) {
    fprintf(stderr, "Usage: %s <num_nodes> <num_edges>\n", argv[0]);
    return 1;
  }

  int num_nodes = atoi(argv[1]);
  int num_edges = atoi(argv[2]);

  circuit_t *circuit = create_circuit(num_nodes, num_edges);
  if (!circuit) {
    fprintf(stderr, "Failed to create circuit\n");
    return 1;
  }

  for (int i = 0; i < num_nodes; i++) {
    char name[16];
    sprintf(name, "Node %d", i);

    int num_inputs = rand() % 4;
    int num_outputs = rand() % 4;

    int id = add_node(circuit, name, num_inputs, num_outputs);
    if (id < 0) {
      fprintf(stderr, "Failed to add node %d\n", i);
      destroy_circuit(circuit);
      return 1;
    }

    for (int j = 0; j < num_inputs; j++) {
      int src = rand() % num_nodes;

      circuit->nodes[id].inputs[j] = src;
    }

    for (int j = 0; j < num_outputs; j++) {
      int dst = rand() % num_nodes;

      circuit->nodes[id].outputs[j] = dst;
    }
  }

  for (int i = 0; i < num_edges; i++) {
    int src = rand() % num_nodes;
    int dst = rand() % num_nodes;
    int weight = rand() % 10;

    int id = add_edge(circuit, src, dst, weight);
    if (id < 0) {
      fprintf(stderr, "Failed to add edge %d\n", i);
      destroy_circuit(circuit);
      return 1;
    }
  }

  print_circuit(circuit);

  destroy_circuit(circuit);

  return 0;
}