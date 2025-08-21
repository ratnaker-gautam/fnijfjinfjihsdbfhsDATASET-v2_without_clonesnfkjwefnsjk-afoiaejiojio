//GEMINI-pro DATASET v1.0 Category: Classical Circuit Simulator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_WIRES 100

typedef struct node {
  char name[20];
  int value;
  int num_inputs;
  int inputs[MAX_NODES];
  int num_outputs;
  int outputs[MAX_NODES];
} node_t;

typedef struct wire {
  int from;
  int to;
} wire_t;

node_t nodes[MAX_NODES];
wire_t wires[MAX_WIRES];
int num_nodes = 0;
int num_wires = 0;

void add_node(char *name, int value) {
  strcpy(nodes[num_nodes].name, name);
  nodes[num_nodes].value = value;
  nodes[num_nodes].num_inputs = 0;
  nodes[num_nodes].num_outputs = 0;
  num_nodes++;
}

void add_wire(int from, int to) {
  wires[num_wires].from = from;
  wires[num_wires].to = to;
  num_wires++;
}

void simulate() {
  int i, j;
  for (i = 0; i < num_nodes; i++) {
    nodes[i].value = 0;
    for (j = 0; j < nodes[i].num_inputs; j++) {
      nodes[i].value += nodes[nodes[i].inputs[j]].value;
    }
  }
}

void print_results() {
  int i;
  for (i = 0; i < num_nodes; i++) {
    printf("%s = %d\n", nodes[i].name, nodes[i].value);
  }
}

int main() {
  add_node("A", 1);
  add_node("B", 0);
  add_node("C", 0);
  add_node("D", 0);
  add_wire(0, 1);
  add_wire(0, 2);
  add_wire(1, 3);
  add_wire(2, 3);
  simulate();
  print_results();
  return 0;
}