//GEMINI-pro DATASET v1.0 Category: Classical Circuit Simulator ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_NODES 100
#define MAX_EDGES 100

typedef struct {
  int n1, n2;
  double weight;
} edge;

typedef struct {
  int n;
  edge edges[MAX_EDGES];
} graph;

graph g;

void add_edge(int n1, int n2, double weight) {
  g.edges[g.n].n1 = n1;
  g.edges[g.n].n2 = n2;
  g.edges[g.n].weight = weight;
  g.n++;
}

void print_graph() {
  for (int i = 0; i < g.n; i++) {
    printf("%d %d %.2f\n", g.edges[i].n1, g.edges[i].n2, g.edges[i].weight);
  }
}

double get_voltage(int n) {
  double voltage = 0;
  for (int i = 0; i < g.n; i++) {
    if (g.edges[i].n2 == n) {
      voltage += g.edges[i].weight * get_voltage(g.edges[i].n1);
    }
  }
  return voltage;
}

int main() {
  add_edge(0, 1, 1);
  add_edge(1, 2, 1);
  add_edge(2, 3, 1);
  add_edge(3, 0, 1);

  print_graph();

  printf("Voltage at node 3: %.2f\n", get_voltage(3));

  return 0;
}