//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAZE_WIDTH 50
#define MAZE_HEIGHT 25

char maze[MAZE_HEIGHT][MAZE_WIDTH];
int visited[MAZE_HEIGHT][MAZE_WIDTH];
int dx[] = {0, 1, 0, -1};
int dy[] = {-1, 0, 1, 0};

void init_maze() {
  for (int i = 0; i < MAZE_HEIGHT; i++) {
    for (int j = 0; j < MAZE_WIDTH; j++) {
      maze[i][j] = '#';
      visited[i][j] = 0;
    }
  }
}

void print_maze() {
  for (int i = 0; i < MAZE_HEIGHT; i++) {
    for (int j = 0; j < MAZE_WIDTH; j++) {
      printf("%c", maze[i][j]);
    }
    printf("\n");
  }
}

int get_random_neighbor(int x, int y) {
  int num_neighbors = 0;
  int neighbors[4];

  for (int i = 0; i < 4; i++) {
    int nx = x + dx[i];
    int ny = y + dy[i];

    if (nx >= 0 && nx < MAZE_WIDTH && ny >= 0 && ny < MAZE_HEIGHT && !visited[ny][nx]) {
      neighbors[num_neighbors++] = i;
    }
  }

  if (num_neighbors == 0) {
    return -1;  
  } else {
    return neighbors[rand() % num_neighbors];  
  }
}

void generate_maze(int x, int y) {
  visited[y][x] = 1;
  maze[y][x] = ' ';

  int next = get_random_neighbor(x, y);

  while (next != -1) {
    int nx = x + dx[next];
    int ny = y + dy[next];

    generate_maze(nx, ny);

    next = get_random_neighbor(x, y);
  }
}

int main() {
  srand(time(NULL));

  init_maze();
  generate_maze(0, 0);
  print_maze();

  return 0;
}