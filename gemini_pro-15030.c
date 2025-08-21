//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: scalable
#include <stdio.h>
#include <stdlib.h>

// Define the number of nodes in the graph
#define NUM_NODES 5

// Define the number of colors
#define NUM_COLORS 3

// Create a 2D array to represent the adjacency matrix of the graph
int adj_matrix[NUM_NODES][NUM_NODES];

// Create an array to store the color of each node
int node_colors[NUM_NODES];

// Initialize the adjacency matrix to 0
void init_adj_matrix() {
  for (int i = 0; i < NUM_NODES; i++) {
    for (int j = 0; j < NUM_NODES; j++) {
      adj_matrix[i][j] = 0;
    }
  }
}

// Add an edge between two nodes
void add_edge(int node1, int node2) {
  adj_matrix[node1][node2] = 1;
  adj_matrix[node2][node1] = 1;
}

// Print the adjacency matrix
void print_adj_matrix() {
  for (int i = 0; i < NUM_NODES; i++) {
    for (int j = 0; j < NUM_NODES; j++) {
      printf("%d ", adj_matrix[i][j]);
    }
    printf("\n");
  }
}

// Initialize the node colors to -1
void init_node_colors() {
  for (int i = 0; i < NUM_NODES; i++) {
    node_colors[i] = -1;
  }
}

// Check if a color is valid for a node
int is_valid_color(int node, int color) {
  // Iterate over all the neighbors of the node
  for (int i = 0; i < NUM_NODES; i++) {
    // If there is an edge between the node and the neighbor
    if (adj_matrix[node][i] == 1) {
      // And the neighbor has the same color
      if (node_colors[i] == color) {
        // Then the color is not valid
        return 0;
      }
    }
  }

  // Otherwise, the color is valid
  return 1;
}

// Color the graph using the greedy algorithm
void greedy_coloring() {
  // Initialize the node colors
  init_node_colors();

  // Iterate over all the nodes
  for (int i = 0; i < NUM_NODES; i++) {
    // Try all the colors
    for (int j = 0; j < NUM_COLORS; j++) {
      // If the color is valid
      if (is_valid_color(i, j)) {
        // Then assign the color to the node
        node_colors[i] = j;
        break;
      }
    }
  }
}

// Print the node colors
void print_node_colors() {
  for (int i = 0; i < NUM_NODES; i++) {
    printf("Node %d: color %d\n", i, node_colors[i]);
  }
}

// Main function
int main() {
  // Initialize the adjacency matrix
  init_adj_matrix();

  // Add edges to the graph
  add_edge(0, 1);
  add_edge(0, 2);
  add_edge(1, 2);
  add_edge(1, 3);
  add_edge(2, 3);

  // Print the adjacency matrix
  printf("Adjacency matrix:\n");
  print_adj_matrix();

  // Color the graph using the greedy algorithm
  greedy_coloring();

  // Print the node colors
  printf("Node colors:\n");
  print_node_colors();

  return 0;
}