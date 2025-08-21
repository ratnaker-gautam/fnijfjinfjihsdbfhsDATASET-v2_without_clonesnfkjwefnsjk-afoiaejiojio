//MISTRAL-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 11

typedef struct { int x, y; } pos_t;

char maze[WIDTH][HEIGHT];

void rand_init() {
  srand(time(NULL) ^ getpid());
}

int rand_int(int limit) {
  return rand() % limit;
}

void maze_generate(int x, int y, int visited[]) {
  pos_t stack[WIDTH * HEIGHT / 2];
  int top = 0;

  visited[x + y * WIDTH] = 1;
  maze[x][y] = '0';

  stack[top++] = (pos_t) { x, y };

  int dx[4] = {-2, 2, 2, -2};
  int dy[4] = {-1, -1, 1, 1};

  while (top > 0) {
    pos_t current = stack[--top];
    int nx = current.x + dx[rand_int(4)], ny = current.y + dy[rand_int(4)];

    if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT && visited[nx + ny * WIDTH] == 0) {
      visited[nx + ny * WIDTH] = 1;
      maze_generate(nx, ny, visited);
      maze[nx][ny] = '0';
      stack[top++] = current;
    }
  }
}

int main() {
  rand_init();
  pos_t start = {1, 1};
  int visited[WIDTH * HEIGHT] = {0};

  maze_generate(start.x, start.y, visited);

  printf("\e[H\e[J"); // Clear console

  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++)
      putchar(maze[j][i]);
    putchar('\n');
  }

  return 0;
}