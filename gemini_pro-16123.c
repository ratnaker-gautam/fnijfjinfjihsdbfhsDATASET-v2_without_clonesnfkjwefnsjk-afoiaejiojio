//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define WIDTH 50
#define HEIGHT 25

int maze[HEIGHT][WIDTH];  // 0 is empty, 1 is wall
int visited[HEIGHT][WIDTH];  // 0 is unvisited, 1 is visited

void generate_maze();
void print_maze();
void find_path(int x, int y);

int main() {
  srand(time(NULL));
  generate_maze();
  print_maze();
  find_path(1, 1);
  return 0;
}

void generate_maze() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      maze[i][j] = 0;
      visited[i][j] = 0;
    }
  }

  for (int i = 1; i < HEIGHT - 1; i += 2) {
    for (int j = 1; j < WIDTH - 1; j += 2) {
      maze[i][j] = 1;
    }
  }

  for (int i = 1; i < HEIGHT - 1; i += 2) {
    for (int j = 0; j < WIDTH; j += 2) {
      if (rand() % 2 == 0) {
        maze[i][j] = 1;
      }
    }
  }

  for (int i = 0; i < HEIGHT; i += 2) {
    for (int j = 1; j < WIDTH - 1; j += 2) {
      if (rand() % 2 == 0) {
        maze[i][j] = 1;
      }
    }
  }
}

void print_maze() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      if (maze[i][j] == 1) {
        printf("#");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

void find_path(int x, int y) {
  if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
    return;
  }

  if (visited[y][x] == 1) {
    return;
  }

  visited[y][x] = 1;

  if (x == WIDTH - 2 && y == HEIGHT - 2) {
    printf("Path found!\n");
    return;
  }

  find_path(x - 1, y); // left
  find_path(x + 1, y); // right
  find_path(x, y - 1); // up
  find_path(x, y + 1); // down
}