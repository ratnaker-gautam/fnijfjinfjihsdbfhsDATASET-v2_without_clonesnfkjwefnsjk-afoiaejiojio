//GEMINI-pro DATASET v1.0 Category: Classical Circuit Simulator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <complex.h>

#define MAX_NODES 100
#define MAX_CONNECTIONS 500

typedef struct {
  int num_nodes;
  int num_connections;
  double *nodes;
  int *connections;
} circuit;

circuit *create_circuit(int num_nodes, int num_connections) {
  circuit *c = malloc(sizeof(circuit));
  c->num_nodes = num_nodes;
  c->num_connections = num_connections;
  c->nodes = malloc(sizeof(double) * num_nodes);
  c->connections = malloc(sizeof(int) * num_connections * 2);
  return c;
}

void destroy_circuit(circuit *c) {
  free(c->nodes);
  free(c->connections);
  free(c);
}

void connect_nodes(circuit *c, int node1, int node2) {
  c->connections[c->num_connections * 2] = node1;
  c->connections[c->num_connections * 2 + 1] = node2;
  c->num_connections++;
}

void set_node_voltage(circuit *c, int node, double voltage) {
  c->nodes[node] = voltage;
}

double get_node_voltage(circuit *c, int node) {
  return c->nodes[node];
}

void simulate_circuit(circuit *c) {
  // TODO: Implement circuit simulation
}

int main() {
  circuit *c = create_circuit(5, 4);
  connect_nodes(c, 0, 1);
  connect_nodes(c, 1, 2);
  connect_nodes(c, 2, 3);
  connect_nodes(c, 3, 4);
  set_node_voltage(c, 0, 5.0);
  set_node_voltage(c, 4, 0.0);
  simulate_circuit(c);
  for (int i = 0; i < c->num_nodes; i++) {
    printf("Node %d: %f\n", i, get_node_voltage(c, i));
  }
  destroy_circuit(c);
  return 0;
}