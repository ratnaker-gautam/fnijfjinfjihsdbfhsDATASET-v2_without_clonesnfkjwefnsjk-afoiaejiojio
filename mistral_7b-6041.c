//MISTRAL-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 31
#define HEIGHT 11
#define WALL 0
#define PATH 1

typedef struct {
  int x, y;
} point;

void print_maze(int maze[WIDTH][HEIGHT]) {
  int i, j;

  for (i = 0; i < HEIGHT; i++) {
    for (j = 0; j < WIDTH; j++) {
      if (maze[j][i] == WALL)
        printf("#");
      else
        printf(" ");
    }
    printf("\n");
  }
}

void random_walk(int maze[WIDTH][HEIGHT], point *prev, point *curr) {
  int dx[4] = {-1, 0, 1, 0};
  int dy[4] = {0, 1, 0, -1};
  int rand_dir = rand() % 4;

  curr->x = prev->x + dx[rand_dir];
  curr->y = prev->y + dy[rand_dir];

  if (curr->x < 0 || curr->x >= WIDTH || curr->y < 0 || curr->y >= HEIGHT ||
      maze[curr->x][curr->y] == WALL) {
    random_walk(maze, prev, curr);
  } else {
    maze[prev->x][prev->y] = PATH;
    maze[curr->x][curr->y] = PATH;
    prev->x = curr->x;
    prev->y = curr->y;
  }
}

int main() {
  int maze[WIDTH][HEIGHT];
  point start = {0, 0};
  point end = {WIDTH - 1, HEIGHT - 1};
  point prev = {-1, -1};
  point curr = {start.x, start.y};

  srand(time(NULL));

  for (int i = 0; i < WIDTH; i++)
    for (int j = 0; j < HEIGHT; j++)
      maze[i][j] = WALL;

  maze[start.x][start.y] = PATH;

  while (curr.x != end.x || curr.y != end.y) {
    random_walk(maze, &prev, &curr);
  }

  print_maze(maze);

  return 0;
}