//GEMINI-pro DATASET v1.0 Category: Classical Circuit Simulator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <complex.h>

#define MAX_NODES 100
#define MAX_EDGES 1000
#define MAX_NAME_LENGTH 20

typedef struct {
  int id;
  char name[MAX_NAME_LENGTH];
  double complex voltage;
  double current;
  int num_edges;
  int edges[MAX_EDGES];
} Node;

typedef struct {
  int id;
  char name[MAX_NAME_LENGTH];
  double resistance;
  int node1;
  int node2;
} Edge;

typedef struct {
  int num_nodes;
  Node nodes[MAX_NODES];
  int num_edges;
  Edge edges[MAX_EDGES];
} Circuit;

void print_circuit(Circuit *circuit) {
  printf("Circuit:\n");
  for (int i = 0; i < circuit->num_nodes; i++) {
    printf("  Node: %s (%d)\n", circuit->nodes[i].name, circuit->nodes[i].id);
    printf("    Voltage: %lf\n", creal(circuit->nodes[i].voltage));
    printf("    Current: %lf\n", circuit->nodes[i].current);
    printf("    Edges: ");
    for (int j = 0; j < circuit->nodes[i].num_edges; j++) {
      printf("%d ", circuit->nodes[i].edges[j]);
    }
    printf("\n");
  }

  for (int i = 0; i < circuit->num_edges; i++) {
    printf("  Edge: %s (%d)\n", circuit->edges[i].name, circuit->edges[i].id);
    printf("    Resistance: %lf\n", circuit->edges[i].resistance);
    printf("    Node1: %s (%d)\n", circuit->nodes[circuit->edges[i].node1].name, circuit->nodes[circuit->edges[i].node1].id);
    printf("    Node2: %s (%d)\n", circuit->nodes[circuit->edges[i].node2].name, circuit->nodes[circuit->edges[i].node2].id);
  }
}

int main() {
  Circuit circuit;

  circuit.num_nodes = 3;
  strcpy(circuit.nodes[0].name, "V1");
  circuit.nodes[0].id = 0;
  circuit.nodes[0].voltage = 1.0 + 0.0i;
  circuit.nodes[0].current = 0.0;
  circuit.nodes[0].num_edges = 2;
  circuit.nodes[0].edges[0] = 0;
  circuit.nodes[0].edges[1] = 1;

  strcpy(circuit.nodes[1].name, "R1");
  circuit.nodes[1].id = 1;
  circuit.nodes[1].voltage = 0.0;
  circuit.nodes[1].current = 0.0;
  circuit.nodes[1].num_edges = 2;
  circuit.nodes[1].edges[0] = 0;
  circuit.nodes[1].edges[1] = 2;

  strcpy(circuit.nodes[2].name, "G1");
  circuit.nodes[2].id = 2;
  circuit.nodes[2].voltage = 0.0;
  circuit.nodes[2].current = 0.0;
  circuit.nodes[2].num_edges = 1;
  circuit.nodes[2].edges[0] = 1;

  circuit.num_edges = 2;
  strcpy(circuit.edges[0].name, "E1");
  circuit.edges[0].id = 0;
  circuit.edges[0].resistance = 1.0;
  circuit.edges[0].node1 = 0;
  circuit.edges[0].node2 = 1;

  strcpy(circuit.edges[1].name, "E2");
  circuit.edges[1].id = 1;
  circuit.edges[1].resistance = 2.0;
  circuit.edges[1].node1 = 1;
  circuit.edges[1].node2 = 2;

  print_circuit(&circuit);

  return 0;
}