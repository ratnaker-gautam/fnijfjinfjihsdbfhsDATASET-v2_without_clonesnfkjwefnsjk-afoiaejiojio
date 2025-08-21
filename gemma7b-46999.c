//Gemma-7B DATASET v1.0 Category: Graph Coloring Problem ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

typedef struct Node {
  int data;
  struct Node* next;
} Node;

void insertAtTail(Node** head, int data) {
  Node* newNode = (Node*)malloc(sizeof(Node));
  newNode->data = data;
  newNode->next = NULL;

  if (*head == NULL) {
    *head = newNode;
  } else {
    (*head)->next = newNode;
  }
}

int main() {
  Node* graph = NULL;

  // Insert nodes into the graph
  insertAtTail(&graph, 0);
  insertAtTail(&graph, 1);
  insertAtTail(&graph, 2);
  insertAtTail(&graph, 3);
  insertAtTail(&graph, 4);

  // Color the nodes
  colorNodes(graph, 3);

  // Print the colored nodes
  printNodes(graph);

  return 0;
}

void colorNodes(Node* graph, int color) {
  Node* current = graph;

  while (current) {
    current->data = color;
    current = current->next;
  }
}

void printNodes(Node* graph) {
  Node* current = graph;

  while (current) {
    printf("%d ", current->data);
    current = current->next;
  }

  printf("\n");
}