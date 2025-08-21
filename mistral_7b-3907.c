//MISTRAL-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 41
#define HEIGHT 21

char maze[WIDTH][HEIGHT];
int visited[WIDTH][HEIGHT];

void die() {
  printf("YOU DIED!!!\n");
  exit(EXIT_FAILURE);
}

void print_maze() {
  int x, y;

  for (y = 0; y < HEIGHT; y++) {
    for (x = 0; x < WIDTH; x++) {
      if (x == 0 || x == WIDTH - 1 || y == 0 || y == HEIGHT - 1) {
        printf("%c ", maze[x][y] | 0x20);
      } else {
        printf("%c", visited[x][y] ? "#" : maze[x][y]);
      }
    }
    printf("\n");
  }
}

void generate_maze(int x, int y) {
  int dx[4] = {-1, 0, 1, 0};
  int dy[4] = {0, 1, 0, -1};
  int random_index;

  visited[x][y] = 1;
  maze[x][y] = ' ';

  while (1) {
    random_index = rand() % 4;
    if (maze_valid_move(x + dx[random_index], y + dy[random_index])) {
      maze[x + dx[random_index]][y + dy[random_index]] = ' ';
      generate_maze(x + dx[random_index], y + dy[random_index]);
      break;
    }
  }
}

int maze_valid_move(int x, int y) {
  if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
    return 0;
  }

  if (maze[x][y] == '#') {
    return 1;
  }

  if (visited[x][y]) {
    return 0;
  }

  return 1;
}

int main() {
  srand(time(NULL));

  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      maze[i][j] = '#';
      visited[i][j] = 0;
    }
  }

  maze[WIDTH / 2][HEIGHT / 2] = 'S'; // starting point

  generate_maze(WIDTH / 2, HEIGHT / 2);

  print_maze();

  while (1) {
    int x, y;

    scanf("%d%d", &x, &y);

    if (x == 'q' && y == 'q') {
      break;
    }

    if (maze[x][y] != '#') {
      maze[x][y] = ' ';
      visited[x][y] = 1;
    } else {
      printf("You hit a wall!\n");
    }

    print_maze();
  }

  return 0;
}