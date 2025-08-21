//GEMINI-pro DATASET v1.0 Category: Pathfinding algorithms ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// The size of the grid.
#define SIZE 10

// The start and end points.
#define START_X 0
#define START_Y 0
#define END_X 9
#define END_Y 9

// The grid.
int grid[SIZE][SIZE];

// The queue of nodes to visit.
typedef struct node {
  int x;
  int y;
  int distance;
} node;

node queue[SIZE * SIZE];
int head = 0;
int tail = 0;

// The distance to the end point for each node.
int distance[SIZE][SIZE];

// The path from the start point to the end point.
node path[SIZE * SIZE];
int path_length = 0;

// Initialize the grid.
void init_grid() {
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      grid[i][j] = 1;
    }
  }
}

// Print the grid.
void print_grid() {
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

// Add a node to the queue.
void enqueue(node n) {
  queue[tail] = n;
  tail = (tail + 1) % (SIZE * SIZE);
}

// Remove a node from the queue.
node dequeue() {
  node n = queue[head];
  head = (head + 1) % (SIZE * SIZE);
  return n;
}

// Check if the queue is empty.
int is_empty() {
  return head == tail;
}

// Calculate the distance to the end point for a node.
int calculate_distance(node n) {
  return abs(n.x - END_X) + abs(n.y - END_Y);
}

// Find the path from the start point to the end point.
void find_path() {
  // Initialize the queue.
  node start = {START_X, START_Y, 0};
  enqueue(start);

  // Initialize the distance to the end point for each node.
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      distance[i][j] = -1;
    }
  }

  // Initialize the path from the start point to the end point.
  path_length = 0;

  // While the queue is not empty.
  while (!is_empty()) {
    // Dequeue the node with the smallest distance to the end point.
    node n = dequeue();

    // If the node is the end point, we have found the path.
    if (n.x == END_X && n.y == END_Y) {
      path[path_length] = n;
      path_length++;
      break;
    }

    // If the node is not the end point, add its neighbors to the queue.
    for (int i = -1; i <= 1; i++) {
      for (int j = -1; j <= 1; j++) {
        if (i == 0 && j == 0) {
          continue;
        }

        int x = n.x + i;
        int y = n.y + j;

        if (x >= 0 && x < SIZE && y >= 0 && y < SIZE && grid[x][y] == 1) {
          node neighbor = {x, y, n.distance + 1};
          if (distance[x][y] == -1 || distance[x][y] > neighbor.distance) {
            distance[x][y] = neighbor.distance;
            enqueue(neighbor);
          }
        }
      }
    }
  }
}

// Print the path from the start point to the end point.
void print_path() {
  for (int i = path_length - 1; i >= 0; i--) {
    printf("(%d, %d)\n", path[i].x, path[i].y);
  }
}

// Main function.
int main() {
  // Initialize the grid.
  init_grid();

  // Find the path from the start point to the end point.
  find_path();

  // Print the path from the start point to the end point.
  print_path();

  return 0;
}