//GEMINI-pro DATASET v1.0 Category: Classical Circuit Simulator ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
  char *name;
  int value;
  struct node *next;
} node;

typedef struct circuit {
  char *name;
  int num_nodes;
  node *nodes;
} circuit;

circuit *create_circuit(char *name, int num_nodes) {
  circuit *c = (circuit *)malloc(sizeof(circuit));
  c->name = (char *)malloc(strlen(name) + 1);
  strcpy(c->name, name);
  c->num_nodes = num_nodes;
  c->nodes = (node *)malloc(sizeof(node) * num_nodes);
  return c;
}

void destroy_circuit(circuit *c) {
  free(c->name);
  free(c->nodes);
  free(c);
}

node *get_node(circuit *c, char *name) {
  for (int i = 0; i < c->num_nodes; i++) {
    if (strcmp(c->nodes[i].name, name) == 0) {
      return &c->nodes[i];
    }
  }
  return NULL;
}

int simulate_circuit(circuit *c) {
  for (int i = 0; i < c->num_nodes; i++) {
    node *n = &c->nodes[i];
    if (n->value == -1) {
      n->value = 0;
      for (node *j = n->next; j != NULL; j = j->next) {
        j->value = 1;
      }
      return simulate_circuit(c);
    }
  }
  return 1;
}

int main() {
  circuit *c = create_circuit("puzzle", 10);
  c->nodes[0].name = "A";
  c->nodes[1].name = "B";
  c->nodes[2].name = "C";
  c->nodes[3].name = "D";
  c->nodes[4].name = "E";
  c->nodes[5].name = "F";
  c->nodes[6].name = "G";
  c->nodes[7].name = "H";
  c->nodes[8].name = "I";
  c->nodes[9].name = "J";
  c->nodes[0].value = -1;
  c->nodes[0].next = &c->nodes[1];
  c->nodes[0].next->next = &c->nodes[2];
  c->nodes[0].next->next->next = &c->nodes[3];
  c->nodes[1].next = &c->nodes[4];
  c->nodes[1].next->next = &c->nodes[5];
  c->nodes[2].next = &c->nodes[6];
  c->nodes[2].next->next = &c->nodes[7];
  c->nodes[3].next = &c->nodes[8];
  c->nodes[3].next->next = &c->nodes[9];
  if (simulate_circuit(c)) {
    printf("Circuit is solvable\n");
  } else {
    printf("Circuit is not solvable\n");
  }
  destroy_circuit(c);
  return 0;
}