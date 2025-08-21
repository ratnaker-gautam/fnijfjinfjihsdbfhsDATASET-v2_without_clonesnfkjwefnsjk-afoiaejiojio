//Code Llama-13B DATASET v1.0 Category: Maze Route Finder ; Style: Cyberpunk
// Cyberpunk Maze Route Finder
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

typedef struct {
  int x;
  int y;
} Position;

int maze[WIDTH][HEIGHT];

void init_maze() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      maze[i][j] = rand() % 2;
    }
  }
}

void print_maze() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      if (maze[i][j] == 0) {
        printf(".");
      } else {
        printf("#");
      }
    }
    printf("\n");
  }
}

void find_route(Position start, Position goal) {
  int visited[WIDTH][HEIGHT];
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      visited[i][j] = 0;
    }
  }
  Position curr = start;
  visited[curr.x][curr.y] = 1;
  while (curr.x != goal.x || curr.y != goal.y) {
    int x = curr.x + rand() % 3 - 1;
    int y = curr.y + rand() % 3 - 1;
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && maze[x][y] == 0 && visited[x][y] == 0) {
      curr.x = x;
      curr.y = y;
      visited[x][y] = 1;
    }
  }
  printf("Found route from (%d, %d) to (%d, %d)\n", start.x, start.y, goal.x, goal.y);
}

int main() {
  srand(time(NULL));
  init_maze();
  print_maze();
  Position start = {.x = 0, .y = 0};
  Position goal = {.x = WIDTH - 1, .y = HEIGHT - 1};
  find_route(start, goal);
  return 0;
}