//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 20

char maze[HEIGHT][WIDTH];
int visited[HEIGHT][WIDTH];

void generate_maze() {
  srand(time(NULL));

  // Initialize the maze
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      maze[i][j] = '#';
      visited[i][j] = 0;
    }
  }

  // Create the entrance
  int x = rand() % WIDTH;
  int y = rand() % HEIGHT;
  maze[y][x] = ' ';
  visited[y][x] = 1;

  // Generate the maze recursively
  generate_maze_helper(x, y);
}

void generate_maze_helper(int x, int y) {
  // Check if the current position is a dead end
  if (is_dead_end(x, y)) {
    return;
  }

  // Choose a random direction to move in
  int directions[4] = {0, 1, 2, 3};
  shuffle(directions, 4);

  for (int i = 0; i < 4; i++) {
    int dx = 0;
    int dy = 0;

    switch (directions[i]) {
      case 0:
        dx = -1;
        break;
      case 1:
        dx = 1;
        break;
      case 2:
        dy = -1;
        break;
      case 3:
        dy = 1;
        break;
    }

    // Check if the new position is valid and has not been visited
    if (is_valid_position(x + dx, y + dy) && !visited[y + dy][x + dx]) {
      // Mark the new position as visited
      visited[y + dy][x + dx] = 1;

      // Carve a path to the new position
      maze[y + dy][x + dx] = ' ';

      // Recursively generate the maze from the new position
      generate_maze_helper(x + dx, y + dy);
    }
  }
}

int is_dead_end(int x, int y) {
  // Check if the current position is surrounded by walls on all sides
  int num_walls = 0;
  if (maze[y - 1][x] == '#') {
    num_walls++;
  }
  if (maze[y + 1][x] == '#') {
    num_walls++;
  }
  if (maze[y][x - 1] == '#') {
    num_walls++;
  }
  if (maze[y][x + 1] == '#') {
    num_walls++;
  }

  return num_walls == 4;
}

int is_valid_position(int x, int y) {
  // Check if the position is within the bounds of the maze
  if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
    return 0;
  }

  // Check if the position is a wall
  if (maze[y][x] == '#') {
    return 0;
  }

  return 1;
}

void shuffle(int *array, int size) {
  for (int i = 0; i < size - 1; i++) {
    int j = rand() % (size - i) + i;
    int temp = array[i];
    array[i] = array[j];
    array[j] = temp;
  }
}

void print_maze() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", maze[i][j]);
    }
    printf("\n");
  }
}

int main() {
  generate_maze();
  print_maze();

  return 0;
}