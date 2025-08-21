//GEMINI-pro DATASET v1.0 Category: Graph representation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

// Define the maximum number of vertices in the graph
#define MAX_VERTICES 20

// Define the data structure for the adjacency matrix
int adjacency_matrix[MAX_VERTICES][MAX_VERTICES];

// Define the data structure for the vertex
typedef struct vertex {
  int value;
  bool visited;
} vertex;

// Define the data structure for the queue
typedef struct queue {
  int front, rear;
  int capacity;
  vertex* array;
} queue;

// Function to create a new queue
queue* create_queue(int capacity) {
  queue* q = malloc(sizeof(queue));
  q->front = q->rear = -1;
  q->capacity = capacity;
  q->array = malloc(q->capacity * sizeof(vertex));
  return q;
}

// Function to check if the queue is full
bool is_full(queue* q) {
  return (q->rear == q->capacity - 1);
}

// Function to check if the queue is empty
bool is_empty(queue* q) {
  return (q->front == -1);
}

// Function to add an element to the rear of the queue
void enqueue(queue* q, vertex v) {
  if (is_full(q)) {
    printf("Queue is full\n");
    return;
  } else {
    q->array[++q->rear] = v;
  }
}

// Function to remove an element from the front of the queue
vertex dequeue(queue* q) {
  if (is_empty(q)) {
    printf("Queue is empty\n");
    return;
  } else {
    return q->array[q->front++];
  }
}

// Function to print the queue
void print_queue(queue* q) {
  int i;
  printf("Queue: ");
  for (i = q->front; i <= q->rear; i++) {
    printf("%d ", q->array[i].value);
  }
  printf("\n");
}

// Function to create a new graph
void create_graph(int vertices) {
  // Initialize the adjacency matrix to 0
  for (int i = 0; i < vertices; i++) {
    for (int j = 0; j < vertices; j++) {
      adjacency_matrix[i][j] = 0;
    }
  }
}

// Function to add an edge to the graph
void add_edge(int source, int destination) {
  // Add the edge to the adjacency matrix
  adjacency_matrix[source][destination] = 1;
}

// Function to print the graph
void print_graph(int vertices) {
  // Print the adjacency matrix
  for (int i = 0; i < vertices; i++) {
    for (int j = 0; j < vertices; j++) {
      printf("%d ", adjacency_matrix[i][j]);
    }
    printf("\n");
  }
}

// Function to perform a breadth-first search on the graph
void breadth_first_search(int starting_vertex) {
  // Create a queue to store the vertices to be visited
  queue* q = create_queue(MAX_VERTICES);

  // Create a vertex to store the starting vertex
  vertex v;
  v.value = starting_vertex;
  v.visited = true;

  // Enqueue the starting vertex
  enqueue(q, v);

  // While the queue is not empty
  while (!is_empty(q)) {
    // Dequeue the first vertex in the queue
    v = dequeue(q);

    // Print the value of the vertex
    printf("%d ", v.value);

    // For each vertex adjacent to the dequeued vertex
    for (int i = 0; i < MAX_VERTICES; i++) {
      // If the adjacent vertex is not visited
      if (!adjacency_matrix[v.value][i]) {
        // Create a new vertex to store the adjacent vertex
        vertex u;
        u.value = i;
        u.visited = true;

        // Enqueue the adjacent vertex
        enqueue(q, u);
      }
    }
  }
}

// Driver code
int main() {
  // Create a graph with 6 vertices
  create_graph(6);

  // Add edges to the graph
  add_edge(0, 1);
  add_edge(0, 2);
  add_edge(1, 2);
  add_edge(1, 3);
  add_edge(1, 4);
  add_edge(2, 4);
  add_edge(4, 5);

  // Print the graph
  print_graph(6);

  // Perform a breadth-first search starting from vertex 0
  breadth_first_search(0);

  return 0;
}