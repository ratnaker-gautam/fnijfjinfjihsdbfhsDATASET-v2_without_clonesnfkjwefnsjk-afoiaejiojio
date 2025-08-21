//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

struct Cell {
  int north;
  int east;
  int south;
  int west;
};

struct Maze {
  struct Cell cells[WIDTH][HEIGHT];
  int start_x;
  int start_y;
  int end_x;
  int end_y;
};

void init_maze(struct Maze *maze) {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      maze->cells[i][j].north = 1;
      maze->cells[i][j].east = 1;
      maze->cells[i][j].south = 1;
      maze->cells[i][j].west = 1;
    }
  }
}

void generate_maze(struct Maze *maze) {
  srand(time(NULL));

  int x = maze->start_x;
  int y = maze->start_y;

  while (!(x == maze->end_x && y == maze->end_y)) {
    int directions[4];
    int num_directions = 0;

    if (x > 0 && maze->cells[x - 1][y].west == 1) {
      directions[num_directions++] = 0;
    }
    if (y > 0 && maze->cells[x][y - 1].north == 1) {
      directions[num_directions++] = 1;
    }
    if (x < WIDTH - 1 && maze->cells[x + 1][y].east == 1) {
      directions[num_directions++] = 2;
    }
    if (y < HEIGHT - 1 && maze->cells[x][y + 1].south == 1) {
      directions[num_directions++] = 3;
    }

    if (num_directions > 0) {
      int direction = directions[rand() % num_directions];

      switch (direction) {
        case 0:
          maze->cells[x][y].west = 0;
          maze->cells[x - 1][y].east = 0;
          x--;
          break;
        case 1:
          maze->cells[x][y].north = 0;
          maze->cells[x][y - 1].south = 0;
          y--;
          break;
        case 2:
          maze->cells[x][y].east = 0;
          maze->cells[x + 1][y].west = 0;
          x++;
          break;
        case 3:
          maze->cells[x][y].south = 0;
          maze->cells[x][y + 1].north = 0;
          y++;
          break;
      }
    } else {
      // Dead end, backtrack
      switch (rand() % 4) {
        case 0:
          x++;
          break;
        case 1:
          x--;
          break;
        case 2:
          y++;
          break;
        case 3:
          y--;
          break;
      }
    }
  }
}

void print_maze(struct Maze *maze) {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      if (maze->cells[i][j].north == 1) {
        printf("+---+");
      } else {
        printf("+   +");
      }
    }
    printf("+\n");

    for (int j = 0; j < HEIGHT; j++) {
      if (maze->cells[i][j].west == 1) {
        printf("|   ");
      } else {
        printf("    ");
      }

      if (i == maze->start_x && j == maze->start_y) {
        printf("S");
      } else if (i == maze->end_x && j == maze->end_y) {
        printf("E");
      } else {
        printf(" ");
      }

      if (maze->cells[i][j].east == 1) {
        printf("   |");
      } else {
        printf("    ");
      }
    }
    printf("|\n");
  }

  for (int j = 0; j < HEIGHT; j++) {
    printf("+---+");
  }
  printf("+\n");
}

int main() {
  struct Maze maze;

  maze.start_x = 0;
  maze.start_y = 0;
  maze.end_x = WIDTH - 1;
  maze.end_y = HEIGHT - 1;

  init_maze(&maze);
  generate_maze(&maze);
  print_maze(&maze);

  return 0;
}