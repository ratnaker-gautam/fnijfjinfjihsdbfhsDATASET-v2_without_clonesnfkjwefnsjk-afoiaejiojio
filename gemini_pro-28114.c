//GEMINI-pro DATASET v1.0 Category: Classical Circuit Simulator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>
#include <math.h>

#define MAX_NODES 100
#define MAX_EDGES 1000

typedef struct {
  double real;
  double imag;
} complex_t;

typedef struct {
  int num_nodes;
  int num_edges;
  complex_t* nodes;
  int* edges;
} circuit_t;

circuit_t* create_circuit(int num_nodes, int num_edges) {
  circuit_t* circuit = malloc(sizeof(circuit_t));
  circuit->num_nodes = num_nodes;
  circuit->num_edges = num_edges;
  circuit->nodes = malloc(num_nodes * sizeof(complex_t));
  circuit->edges = malloc(num_edges * 2 * sizeof(int));
  return circuit;
}

void destroy_circuit(circuit_t* circuit) {
  free(circuit->nodes);
  free(circuit->edges);
  free(circuit);
}

void add_edge(circuit_t* circuit, int node1, int node2) {
  circuit->edges[circuit->num_edges * 2] = node1;
  circuit->edges[circuit->num_edges * 2 + 1] = node2;
  circuit->num_edges++;
}

void print_circuit(circuit_t* circuit) {
  printf("Circuit:\n");
  for (int i = 0; i < circuit->num_nodes; i++) {
    printf("Node %d: (%f, %f)\n", i, circuit->nodes[i].real, circuit->nodes[i].imag);
  }
  for (int i = 0; i < circuit->num_edges; i++) {
    printf("Edge %d: (%d, %d)\n", i, circuit->edges[i * 2], circuit->edges[i * 2 + 1]);
  }
}

int main() {
  // Create a circuit with 5 nodes and 4 edges
  circuit_t* circuit = create_circuit(5, 4);

  // Add the nodes to the circuit
  circuit->nodes[0] = (complex_t){1.0, 0.0};
  circuit->nodes[1] = (complex_t){0.0, 1.0};
  circuit->nodes[2] = (complex_t){-1.0, 0.0};
  circuit->nodes[3] = (complex_t){0.0, -1.0};
  circuit->nodes[4] = (complex_t){0.0, 0.0};

  // Add the edges to the circuit
  add_edge(circuit, 0, 1);
  add_edge(circuit, 1, 2);
  add_edge(circuit, 2, 3);
  add_edge(circuit, 3, 4);

  // Print the circuit
  print_circuit(circuit);

  // Destroy the circuit
  destroy_circuit(circuit);

  return 0;
}