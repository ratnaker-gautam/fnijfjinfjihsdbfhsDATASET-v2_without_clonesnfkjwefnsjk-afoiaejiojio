//GEMINI-pro DATASET v1.0 Category: Graph representation ; Style: multi-threaded
#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>

// Define the graph structure
typedef struct graph {
  int num_vertices;
  int num_edges;
  int **adj_matrix;
} graph_t;

// Define the thread structure
typedef struct thread_data {
  graph_t *graph;
  int start_vertex;
  int end_vertex;
  int *visited;
} thread_data_t;

// Function to create a new graph
graph_t *create_graph(int num_vertices, int num_edges) {
  graph_t *graph = (graph_t *)malloc(sizeof(graph_t));
  graph->num_vertices = num_vertices;
  graph->num_edges = num_edges;

  // Allocate memory for the adjacency matrix
  graph->adj_matrix = (int **)malloc(num_vertices * sizeof(int *));
  for (int i = 0; i < num_vertices; i++) {
    graph->adj_matrix[i] = (int *)malloc(num_vertices * sizeof(int));
  }

  // Initialize the adjacency matrix to 0
  for (int i = 0; i < num_vertices; i++) {
    for (int j = 0; j < num_vertices; j++) {
      graph->adj_matrix[i][j] = 0;
    }
  }

  return graph;
}

// Function to add an edge to a graph
void add_edge(graph_t *graph, int start_vertex, int end_vertex) {
  graph->adj_matrix[start_vertex][end_vertex] = 1;
}

// Function to perform a depth-first search on a graph
void *depth_first_search(void *data) {
  thread_data_t *thread_data = (thread_data_t *)data;

  // Get the graph, start vertex, and end vertex from the thread data
  graph_t *graph = thread_data->graph;
  int start_vertex = thread_data->start_vertex;
  int end_vertex = thread_data->end_vertex;

  // Allocate memory for the visited array
  thread_data->visited = (int *)malloc(graph->num_vertices * sizeof(int));

  // Initialize the visited array to 0
  for (int i = 0; i < graph->num_vertices; i++) {
    thread_data->visited[i] = 0;
  }

  // Perform a depth-first search on the graph
  depth_first_search_recursive(graph, start_vertex, end_vertex, thread_data->visited);

  // Free the memory for the visited array
  free(thread_data->visited);

  // Return NULL to indicate that the thread has finished
  return NULL;
}

// Recursive function to perform a depth-first search on a graph
void depth_first_search_recursive(graph_t *graph, int start_vertex, int end_vertex, int *visited) {
  // Mark the start vertex as visited
  visited[start_vertex] = 1;

  // If the start vertex is the end vertex, then we have found a path from the start vertex to the end vertex
  if (start_vertex == end_vertex) {
    // Print the path
    printf("Path found: ");
    for (int i = 0; i < graph->num_vertices; i++) {
      if (visited[i]) {
        printf("%d ", i);
      }
    }
    printf("\n");
  } else {
    // For each unvisited neighbor of the start vertex, perform a depth-first search on the neighbor
    for (int i = 0; i < graph->num_vertices; i++) {
      if (!visited[i] && graph->adj_matrix[start_vertex][i]) {
        depth_first_search_recursive(graph, i, end_vertex, visited);
      }
    }
  }
}

// Main function
int main() {
  // Create a new graph
  graph_t *graph = create_graph(5, 6);

  // Add edges to the graph
  add_edge(graph, 0, 1);
  add_edge(graph, 0, 2);
  add_edge(graph, 1, 3);
  add_edge(graph, 1, 4);
  add_edge(graph, 2, 4);
  add_edge(graph, 3, 4);

  // Create a thread pool
  pthread_t threads[4];

  // Create thread data for each thread
  thread_data_t thread_data[4];
  thread_data[0].graph = graph;
  thread_data[0].start_vertex = 0;
  thread_data[0].end_vertex = 4;
  thread_data[1].graph = graph;
  thread_data[1].start_vertex = 1;
  thread_data[1].end_vertex = 4;
  thread_data[2].graph = graph;
  thread_data[2].start_vertex = 2;
  thread_data[2].end_vertex = 4;
  thread_data[3].graph = graph;
  thread_data[3].start_vertex = 3;
  thread_data[3].end_vertex = 4;

  // Create the threads
  for (int i = 0; i < 4; i++) {
    pthread_create(&threads[i], NULL, depth_first_search, &thread_data[i]);
  }

  // Wait for the threads to finish
  for (int i = 0; i < 4; i++) {
    pthread_join(threads[i], NULL);
  }

  // Free the memory for the graph
  for (int i = 0; i < graph->num_vertices; i++) {
    free(graph->adj_matrix[i]);
  }
  free(graph->adj_matrix);
  free(graph);

  return 0;
}