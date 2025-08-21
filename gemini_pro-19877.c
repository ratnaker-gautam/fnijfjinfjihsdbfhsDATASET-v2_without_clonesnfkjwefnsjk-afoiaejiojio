//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: excited
#include <stdio.h>
#include <stdlib.h>

#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10

int maze[MAZE_HEIGHT][MAZE_WIDTH] = {
  {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
  {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
  {1, 0, 1, 1, 1, 1, 1, 1, 0, 1},
  {1, 0, 1, 0, 1, 0, 0, 0, 0, 1},
  {1, 0, 1, 0, 1, 0, 1, 1, 0, 1},
  {1, 0, 1, 0, 1, 0, 1, 0, 0, 1},
  {1, 0, 1, 0, 1, 0, 1, 0, 1, 1},
  {1, 0, 1, 0, 1, 0, 1, 1, 0, 1},
  {1, 0, 1, 0, 0, 0, 0, 0, 0, 1},
  {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
};

typedef struct {
  int x;
  int y;
} point;

point start = {1, 1};
point end = {8, 8};

int is_valid_move(point p) {
  return p.x >= 0 && p.x < MAZE_WIDTH && p.y >= 0 && p.y < MAZE_HEIGHT && maze[p.y][p.x] == 0;
}

int find_path(point p) {
  if (p.x == end.x && p.y == end.y) {
    return 1;
  }

  maze[p.y][p.x] = 1;  // Mark the current cell as visited

  // Try to move in all four directions
  if (is_valid_move((point){p.x - 1, p.y})) {
    if (find_path((point){p.x - 1, p.y})) {
      return 1;
    }
  }
  if (is_valid_move((point){p.x + 1, p.y})) {
    if (find_path((point){p.x + 1, p.y})) {
      return 1;
    }
  }
  if (is_valid_move((point){p.x, p.y - 1})) {
    if (find_path((point){p.x, p.y - 1})) {
      return 1;
    }
  }
  if (is_valid_move((point){p.x, p.y + 1})) {
    if (find_path((point){p.x, p.y + 1})) {
      return 1;
    }
  }

  maze[p.y][p.x] = 0;  // Unmark the current cell as visited

  return 0;
}

int main() {
  printf("Let's find a path through this maze!\n");

  if (find_path(start)) {
    printf("Yay! We found a path!\n");
  } else {
    printf("Oh no! There is no path through this maze.\n");
  }

  return 0;
}