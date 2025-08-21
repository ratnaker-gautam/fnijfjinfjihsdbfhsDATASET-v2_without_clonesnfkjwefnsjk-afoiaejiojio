//GEMINI-pro DATASET v1.0 Category: Pac-Man Game Clone ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 28
#define HEIGHT 31

enum Direction { LEFT, UP, RIGHT, DOWN };

struct Pacman {
  int x;
  int y;
  enum Direction direction;
};

struct Ghost {
  int x;
  int y;
  enum Direction direction;
};

struct Maze {
  char cells[WIDTH][HEIGHT];
};

void init_maze(struct Maze *maze) {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      if (i == 0 || i == WIDTH - 1 || j == 0 || j == HEIGHT - 1) {
        maze->cells[i][j] = '#';
      } else {
        maze->cells[i][j] = ' ';
      }
    }
  }
}

void print_maze(struct Maze *maze, struct Pacman *pacman, struct Ghost *ghost) {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      if (pacman->x == i && pacman->y == j) {
        printf("P");
      } else if (ghost->x == i && ghost->y == j) {
        printf("G");
      } else {
        printf("%c", maze->cells[i][j]);
      }
    }
    printf("\n");
  }
}

void move_pacman(struct Pacman *pacman, struct Maze *maze) {
  switch (pacman->direction) {
  case LEFT:
    if (maze->cells[pacman->x - 1][pacman->y] != '#') {
      pacman->x--;
    }
    break;
  case UP:
    if (maze->cells[pacman->x][pacman->y - 1] != '#') {
      pacman->y--;
    }
    break;
  case RIGHT:
    if (maze->cells[pacman->x + 1][pacman->y] != '#') {
      pacman->x++;
    }
    break;
  case DOWN:
    if (maze->cells[pacman->x][pacman->y + 1] != '#') {
      pacman->y++;
    }
    break;
  }
}

void move_ghost(struct Ghost *ghost, struct Pacman *pacman, struct Maze *maze) {
  int dx = pacman->x - ghost->x;
  int dy = pacman->y - ghost->y;

  if (abs(dx) > abs(dy)) {
    if (dx > 0) {
      if (maze->cells[ghost->x + 1][ghost->y] != '#') {
        ghost->direction = RIGHT;
        ghost->x++;
      } else if (maze->cells[ghost->x][ghost->y + 1] != '#') {
        ghost->direction = DOWN;
        ghost->y++;
      } else if (maze->cells[ghost->x][ghost->y - 1] != '#') {
        ghost->direction = UP;
        ghost->y--;
      }
    } else {
      if (maze->cells[ghost->x - 1][ghost->y] != '#') {
        ghost->direction = LEFT;
        ghost->x--;
      } else if (maze->cells[ghost->x][ghost->y + 1] != '#') {
        ghost->direction = DOWN;
        ghost->y++;
      } else if (maze->cells[ghost->x][ghost->y - 1] != '#') {
        ghost->direction = UP;
        ghost->y--;
      }
    }
  } else {
    if (dy > 0) {
      if (maze->cells[ghost->x][ghost->y + 1] != '#') {
        ghost->direction = DOWN;
        ghost->y++;
      } else if (maze->cells[ghost->x + 1][ghost->y] != '#') {
        ghost->direction = RIGHT;
        ghost->x++;
      } else if (maze->cells[ghost->x - 1][ghost->y] != '#') {
        ghost->direction = LEFT;
        ghost->x--;
      }
    } else {
      if (maze->cells[ghost->x][ghost->y - 1] != '#') {
        ghost->direction = UP;
        ghost->y--;
      } else if (maze->cells[ghost->x + 1][ghost->y] != '#') {
        ghost->direction = RIGHT;
        ghost->x++;
      } else if (maze->cells[ghost->x - 1][ghost->y] != '#') {
        ghost->direction = LEFT;
        ghost->x--;
      }
    }
  }
}

int main() {
  struct Maze maze;
  struct Pacman pacman;
  struct Ghost ghost;

  init_maze(&maze);
  pacman.x = 1;
  pacman.y = 1;
  pacman.direction = RIGHT;
  ghost.x = 14;
  ghost.y = 14;
  ghost.direction = LEFT;

  while (1) {
    print_maze(&maze, &pacman, &ghost);

    if (pacman.x == ghost.x && pacman.y == ghost.y) {
      printf("Game over!\n");
      break;
    }

    char c = getchar();
    switch (c) {
    case 'a':
      pacman.direction = LEFT;
      break;
    case 'w':
      pacman.direction = UP;
      break;
    case 'd':
      pacman.direction = RIGHT;
      break;
    case 's':
      pacman.direction = DOWN;
      break;
    case 'q':
      exit(0);
    }

    move_pacman(&pacman, &maze);
    move_ghost(&ghost, &pacman, &maze);
  }

  return 0;
}