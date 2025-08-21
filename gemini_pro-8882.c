//GEMINI-pro DATASET v1.0 Category: Pathfinding algorithms ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 10
#define NUM_OBSTACLES 15

typedef struct {
  int x, y;
} Point;

typedef struct {
  Point start, end;
} Path;

// Create a grid of characters
char grid[GRID_SIZE][GRID_SIZE];

// Create a list of obstacles
Point obstacles[NUM_OBSTACLES];

// Create a path
Path path;

// Initialize the grid
void init_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = '.';
    }
  }
}

// Place obstacles on the grid
void place_obstacles() {
  srand(time(NULL));
  for (int i = 0; i < NUM_OBSTACLES; i++) {
    int x = rand() % GRID_SIZE;
    int y = rand() % GRID_SIZE;
    obstacles[i].x = x;
    obstacles[i].y = y;
    grid[x][y] = '#';
  }
}

// Print the grid
void print_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      printf("%c", grid[i][j]);
    }
    printf("\n");
  }
}

// Find a path from the start point to the end point
int find_path(Point start, Point end) {
  // Initialize the queue
  Point queue[GRID_SIZE * GRID_SIZE];
  int front = 0;
  int rear = 0;

  // Enqueue the starting point
  queue[rear++] = start;

  // While the queue is not empty
  while (front != rear) {
    // Dequeue the next point
    Point current = queue[front++];

    // Check if the current point is the end point
    if (current.x == end.x && current.y == end.y) {
      return 1;
    }

    // Check if the current point is an obstacle
    if (grid[current.x][current.y] == '#') {
      continue;
    }

    // Enqueue the neighbors of the current point
    Point neighbors[4] = {{current.x, current.y - 1}, {current.x, current.y + 1}, {current.x - 1, current.y}, {current.x + 1, current.y}};
    for (int i = 0; i < 4; i++) {
      Point neighbor = neighbors[i];
      if (neighbor.x >= 0 && neighbor.x < GRID_SIZE && neighbor.y >= 0 && neighbor.y < GRID_SIZE) {
        queue[rear++] = neighbor;
      }
    }
  }

  // No path found
  return 0;
}

// Main function
int main() {
  // Initialize the grid
  init_grid();

  // Place obstacles on the grid
  place_obstacles();

  // Print the grid
  print_grid();

  // Get the start and end points
  printf("Enter the coordinates of the start point (x, y): ");
  scanf("%d, %d", &path.start.x, &path.start.y);
  printf("Enter the coordinates of the end point (x, y): ");
  scanf("%d, %d", &path.end.x, &path.end.y);

  // Find a path from the start point to the end point
  int found = find_path(path.start, path.end);

  // Print the result
  if (found) {
    printf("Path found!\n");
  } else {
    printf("No path found.\n");
  }

  return 0;
}