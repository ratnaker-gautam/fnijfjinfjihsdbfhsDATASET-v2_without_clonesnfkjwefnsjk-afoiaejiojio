//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <assert.h>

#define MAZE_WIDTH 16
#define MAZE_HEIGHT 16

typedef struct {
  int x;
  int y;
  int visited;
} Cell;

void print_maze(Cell maze[MAZE_HEIGHT][MAZE_WIDTH]) {
  for (int y = 0; y < MAZE_HEIGHT; y++) {
    for (int x = 0; x < MAZE_WIDTH; x++) {
      if (maze[y][x].visited) {
        printf(" ");
      } else {
        printf("#");
      }
    }
    printf("\n");
  }
}

int main() {
  srand(time(NULL));

  // Initialize the maze
  Cell maze[MAZE_HEIGHT][MAZE_WIDTH];
  for (int y = 0; y < MAZE_HEIGHT; y++) {
    for (int x = 0; x < MAZE_WIDTH; x++) {
      maze[y][x].x = x;
      maze[y][x].y = y;
      maze[y][x].visited = 0;
    }
  }

  // Create the maze
  int current_x = 0;
  int current_y = 0;
  maze[current_y][current_x].visited = 1;
  int num_visited = 1;
  while (num_visited < MAZE_WIDTH * MAZE_HEIGHT) {
    // Get a list of unvisited neighbors
    Cell neighbors[4];
    int num_neighbors = 0;
    if (current_x > 0 && !maze[current_y][current_x - 1].visited) {
      neighbors[num_neighbors].x = current_x - 1;
      neighbors[num_neighbors].y = current_y;
      num_neighbors++;
    }
    if (current_y > 0 && !maze[current_y - 1][current_x].visited) {
      neighbors[num_neighbors].x = current_x;
      neighbors[num_neighbors].y = current_y - 1;
      num_neighbors++;
    }
    if (current_x < MAZE_WIDTH - 1 && !maze[current_y][current_x + 1].visited) {
      neighbors[num_neighbors].x = current_x + 1;
      neighbors[num_neighbors].y = current_y;
      num_neighbors++;
    }
    if (current_y < MAZE_HEIGHT - 1 && !maze[current_y + 1][current_x].visited) {
      neighbors[num_neighbors].x = current_x;
      neighbors[num_neighbors].y = current_y + 1;
      num_neighbors++;
    }

    // If there are no unvisited neighbors, backtrack
    if (num_neighbors == 0) {
      do {
        current_x--;
        current_y--;
      } while (maze[current_y][current_x].visited);
      continue;
    }

    // Choose a random neighbor
    int random_neighbor = rand() % num_neighbors;
    current_x = neighbors[random_neighbor].x;
    current_y = neighbors[random_neighbor].y;
    maze[current_y][current_x].visited = 1;
    num_visited++;
  }

  // Print the maze
  print_maze(maze);

  return 0;
}