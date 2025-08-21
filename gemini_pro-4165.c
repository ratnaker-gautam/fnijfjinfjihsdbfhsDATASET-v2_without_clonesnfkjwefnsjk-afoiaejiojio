//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Number of nodes in the graph
#define N 100

// Number of colors
#define K 10

// Adjacency matrix
int adj[N][N];

// Color of each node
int color[N];

// Function to check if a coloring is valid
int is_valid_coloring() {
  for (int i = 0; i < N; i++) {
    for (int j = i + 1; j < N; j++) {
      if (adj[i][j] == 1 && color[i] == color[j]) {
        return 0;
      }
    }
  }
  return 1;
}

// Function to generate a random coloring
void generate_random_coloring() {
  for (int i = 0; i < N; i++) {
    color[i] = rand() % K;
  }
}

// Function to print the coloring
void print_coloring() {
  for (int i = 0; i < N; i++) {
    printf("Node %d: %d\n", i, color[i]);
  }
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate the adjacency matrix
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      adj[i][j] = rand() % 2;
    }
  }

  // Generate a random coloring
  generate_random_coloring();

  // Check if the coloring is valid
  if (is_valid_coloring()) {
    printf("Valid coloring:\n");
    print_coloring();
  } else {
    printf("Invalid coloring.\n");
  }

  return 0;
}