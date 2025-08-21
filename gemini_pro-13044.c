//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the number of vertices in the graph
#define NUM_VERTICES 5

// Define the number of colors
#define NUM_COLORS 3

// Create a 2D array to represent the adjacency matrix of the graph
int adjacency_matrix[NUM_VERTICES][NUM_VERTICES];

// Create an array to store the colors of the vertices
int vertex_colors[NUM_VERTICES];

// Function to check if the graph is valid for coloring
bool is_valid_coloring() {
  // Iterate over all pairs of vertices
  for (int i = 0; i < NUM_VERTICES; i++) {
    for (int j = i + 1; j < NUM_VERTICES; j++) {
      // Check if the vertices are adjacent
      if (adjacency_matrix[i][j] == 1) {
        // Check if the vertices have the same color
        if (vertex_colors[i] == vertex_colors[j]) {
          return false;
        }
      }
    }
  }

  // If no conflicts are found, return true
  return true;
}

// Function to find the minimum number of colors needed to color the graph
int find_min_colors() {
  // Set the initial number of colors to 1
  int num_colors = 1;

  // Iterate until a valid coloring is found
  while (!is_valid_coloring()) {
    // Increment the number of colors
    num_colors++;

    // Reset the vertex colors
    for (int i = 0; i < NUM_VERTICES; i++) {
      vertex_colors[i] = 0;
    }
  }

  // Return the minimum number of colors
  return num_colors;
}

// Function to print the coloring of the graph
void print_coloring() {
  // Iterate over all vertices
  for (int i = 0; i < NUM_VERTICES; i++) {
    // Print the vertex and its color
    printf("Vertex %d: Color %d\n", i, vertex_colors[i]);
  }
}

// Main function
int main() {
  // Initialize the adjacency matrix
  for (int i = 0; i < NUM_VERTICES; i++) {
    for (int j = 0; j < NUM_VERTICES; j++) {
      adjacency_matrix[i][j] = 0;
    }
  }

  // Set the adjacency matrix for the graph
  adjacency_matrix[0][1] = 1;
  adjacency_matrix[0][2] = 1;
  adjacency_matrix[0][3] = 1;
  adjacency_matrix[1][2] = 1;
  adjacency_matrix[1][3] = 1;
  adjacency_matrix[2][3] = 1;

  // Find the minimum number of colors
  int min_colors = find_min_colors();

  // Print the minimum number of colors
  printf("Minimum number of colors: %d\n", min_colors);

  // Print the coloring of the graph
  print_coloring();

  return 0;
}