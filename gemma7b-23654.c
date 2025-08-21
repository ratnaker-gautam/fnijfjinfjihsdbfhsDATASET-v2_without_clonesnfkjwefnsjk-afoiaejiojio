//Gemma-7B DATASET v1.0 Category: Graph Coloring Problem ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define GRAPH_MAX 100

typedef struct Node {
  int data;
  struct Node* next;
} Node;

void dfs(Node* node, int currentColor, int* visited, int* colors) {
  visited[node->data] = 1;
  colors[node->data] = currentColor;

  for (Node* neighbor = node->next; neighbor; neighbor) {
    if (!visited[neighbor->data]) {
      dfs(neighbor, currentColor, visited, colors);
    }
  }
}

int main() {
  Node* graph[GRAPH_MAX];
  for (int i = 0; i < GRAPH_MAX; i++) {
    graph[i] = NULL;
  }

  graph[0] = graph[1] = graph[2] = graph[3] = graph[4] = graph[5] = graph[6] = graph[7] = graph[8] = graph[9] = graph[10] = malloc(sizeof(Node));
  graph[0]->data = 0;
  graph[1]->data = 1;
  graph[2]->data = 2;
  graph[3]->data = 3;
  graph[4]->data = 4;
  graph[5]->data = 5;
  graph[6]->data = 6;
  graph[7]->data = 7;
  graph[8]->data = 8;
  graph[9]->data = 9;
  graph[10]->data = 10;

  int visited[GRAPH_MAX] = {0};
  int colors[GRAPH_MAX] = {0};

  dfs(graph[0], 0, visited, colors);

  for (int i = 0; i < GRAPH_MAX; i++) {
    printf("Node %d has color %d\n", graph[i]->data, colors[i]);
  }

  return 0;
}