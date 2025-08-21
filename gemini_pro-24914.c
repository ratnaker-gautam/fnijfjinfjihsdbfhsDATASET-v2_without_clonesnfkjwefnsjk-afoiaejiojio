//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 25
#define HEIGHT 25

char maze[HEIGHT][WIDTH];

void generateMaze() {
  int i, j;
  for (i = 0; i < HEIGHT; i++) {
    for (j = 0; j < WIDTH; j++) {
      maze[i][j] = '#';
    }
  }

  int visited[HEIGHT][WIDTH];
  for (i = 0; i < HEIGHT; i++) {
    for (j = 0; j < WIDTH; j++) {
      visited[i][j] = 0;
    }
  }

  int stack[HEIGHT * WIDTH];
  int top = 0;
  int x = rand() % WIDTH;
  int y = rand() % HEIGHT;
  visited[y][x] = 1;
  stack[top++] = y * WIDTH + x;

  while (top > 0) {
    int index = rand() % top;
    int cell = stack[index];
    y = cell / WIDTH;
    x = cell % WIDTH;
    stack[index] = stack[--top];

    int directions[4];
    int numDirections = 0;
    if (y > 0 && !visited[y - 1][x]) {
      directions[numDirections++] = (y - 1) * WIDTH + x;
    }
    if (x < WIDTH - 1 && !visited[y][x + 1]) {
      directions[numDirections++] = y * WIDTH + x + 1;
    }
    if (y < HEIGHT - 1 && !visited[y + 1][x]) {
      directions[numDirections++] = (y + 1) * WIDTH + x;
    }
    if (x > 0 && !visited[y][x - 1]) {
      directions[numDirections++] = y * WIDTH + x - 1;
    }

    if (numDirections > 0) {
      int direction = directions[rand() % numDirections];
      visited[direction / WIDTH][direction % WIDTH] = 1;
      stack[top++] = direction;
    } else {
      maze[y][x] = '.';
    }
  }
}

void printMaze() {
  int i, j;
  for (i = 0; i < HEIGHT; i++) {
    for (j = 0; j < WIDTH; j++) {
      printf("%c", maze[i][j]);
    }
    printf("\n");
  }
}

int main() {
  srand(time(NULL));
  generateMaze();
  printMaze();
  return 0;
}