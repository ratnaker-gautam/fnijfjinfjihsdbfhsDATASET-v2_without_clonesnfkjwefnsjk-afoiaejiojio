//LLAMA2-13B DATASET v1.0 Category: Graph representation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>

// Function to print the graph
void printGraph(int adjacencyMatrix[][10]) {
  int i, j;

  for (i = 0; i < 10; i++) {
    for (j = 0; j < 10; j++) {
      if (adjacencyMatrix[i][j] == 1) {
        printf(" %d -> %d", i + 1, j + 1);
      }
    }
    printf("\n");
  }
}

// Function to create the graph
void createGraph(int adjacencyMatrix[][10]) {
  int i, j, k;

  // Initialize the adjacency matrix with 0s
  for (i = 0; i < 10; i++) {
    for (j = 0; j < 10; j++) {
      adjacencyMatrix[i][j] = 0;
    }
  }

  // Add edges to the graph
  adjacencyMatrix[1][2] = 1; // 1 -> 2
  adjacencyMatrix[2][3] = 1; // 2 -> 3
  adjacencyMatrix[3][4] = 1; // 3 -> 4
  adjacencyMatrix[4][5] = 1; // 4 -> 5
  adjacencyMatrix[5][6] = 1; // 5 -> 6
  adjacencyMatrix[6][7] = 1; // 6 -> 7
  adjacencyMatrix[7][8] = 1; // 7 -> 8
  adjacencyMatrix[8][9] = 1; // 8 -> 9
  adjacencyMatrix[9][0] = 1; // 9 -> 0

  // Print the graph
  printGraph(adjacencyMatrix);
}

int main() {
  int adjacencyMatrix[10][10];

  createGraph(adjacencyMatrix);

  return 0;
}